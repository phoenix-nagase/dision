#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "boot.h"

extern unsigned int SpuSetTransferStartAddr(unsigned int);
extern u32 SpuWrite0(u32 size);
extern void clearBootTasks(void);
extern int VSyncCallback(void(*a)(void));
extern void SsVabClose(short);
extern void SpuQuit(void);
extern void CdFlush(void);
extern void PadStopCom(void);
extern int StopCallback(void);

typedef struct {
    short x, y;
    unsigned short w, h;
    unsigned char r, g, b, pad;
    unsigned short u, v, uw, vh;
    unsigned short tpage, clut;
} Spr;

/* main alternates buffers at offsets 0 and 0x17790 in Japan, 0 and 0x4B90 elsewhere. ClearOTagR
   clears the eight links just before the packet area. */
typedef struct {
    DRAWENV draw;
    DISPENV display;
    u32 ot[8];
#ifdef REGION_INTERNATIONAL
    u32 packets[4800];
#else
    u32 packets[24000];
#endif
} BootBuffer;

typedef struct {
    Spr sprite;
    s16 rows[100];
    int drawHeight, heightPhase, curve, curvePhase;
    int stripeLimit, stripe23, stripe01;
} BootItem;

typedef struct {
    short x, y;
    u16 w, h;
    u8 r, g, b, pad;
    int fC;
} BootRect;

typedef struct {
    s16 masterVolume, vabId;
    s16 f4, fine, note, fA;
    u8 padC[8];
    int voices[3];
    u8 pad20[0x54];
} BootAudio;

typedef struct {
    u16 ids[10];
    u8 pad14[20];
    int count;
} BootPalette;

typedef struct {
    BootBuffer buffers[2];
    u8 bufferIndex;
    u8 pad[3];
    BootBuffer *current;
    u32 *ot;
    u32 *nextPacket;
    int frame;
    int f2EF34;
    int fadeComplete;
    int readComplete;
    BootItem items[5];
    BootItem banners[2];
    BootPalette palette;
    BootRect bar;
    BootRect fade;
    BootAudio audio;
    int phase;
    int phaseChanged;
    u8 padding[4]; /* Extent to the callback array. */
} BootState;

/* Check target offsets even when a field is only accessed from assembly.
   This storage is cleared at startup, outside the verified image. */
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(BootItem) == 0xFC, "boot item stride");
_Static_assert(__builtin_offsetof(BootItem, rows) == 0x18, "row offsets");
_Static_assert(__builtin_offsetof(BootPalette, count) == 0x28, "palette count");
#ifdef REGION_INTERNATIONAL
_Static_assert(__builtin_offsetof(BootState, audio.voices) == 0x9E84, "voice handles");
_Static_assert(__builtin_offsetof(BootState, banners) == 0x9C2C, "banner task argument");
_Static_assert(__builtin_offsetof(BootState, palette) == 0x9E24, "palette state");
_Static_assert(sizeof(BootBuffer) == 0x4B90, "boot buffer stride");
_Static_assert(__builtin_offsetof(BootState, nextPacket) == 0x972C, "packet cursor");
_Static_assert(__builtin_offsetof(BootState, bar) == 0x9E50, "bar position");
_Static_assert(__builtin_offsetof(BootState, phaseChanged) == 0x9EE8, "phase flag");
_Static_assert(sizeof(BootState) == 0x9EF0, "boot state extent");
#else
_Static_assert(__builtin_offsetof(BootState, audio.voices) == 0x2F684, "voice handles");
_Static_assert(__builtin_offsetof(BootState, banners) == 0x2F42C, "banner task argument");
_Static_assert(__builtin_offsetof(BootState, palette) == 0x2F624, "palette state");
_Static_assert(sizeof(BootBuffer) == 0x17790, "boot buffer stride");
_Static_assert(__builtin_offsetof(BootState, nextPacket) == 0x2EF2C, "packet cursor");
_Static_assert(__builtin_offsetof(BootState, bar) == 0x2F650, "bar position");
_Static_assert(__builtin_offsetof(BootState, phaseChanged) == 0x2F6E8, "phase flag");
_Static_assert(sizeof(BootState) == 0x2F6F0, "boot state extent");
#endif
#endif

/* PROTO: The dispatcher handles zero to three arguments. Registered tasks
 * pass the state alone or an item followed by the state. The unused
 * three-argument path forwards all three slots as stored. */
typedef void (*BootCallback)();
typedef struct {
    BootCallback update, draw;
    void *a0;
    BootState *a1;
    int a2;
} BootTask;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(BootTask, a0) == 8, "first task argument");
_Static_assert(sizeof(BootTask) == 0x14, "callback stride");
#endif

#ifdef REGION_INTERNATIONAL
/* The final screen has its own environments, outside the frame buffers. */
static DRAWENV bootEndDraw;
static DISPENV bootEndDisplay;
#endif

/* main passes this same storage to both display setup and the task loop. */
static BootState bootState;
static BootTask bootTasks[1000];

extern CdlFILE bootFile;
#ifdef REGION_INTERNATIONAL
extern void finishBootDisplay(void);
extern const char bootFallbackPath[];
extern int runBootFallback(const char *);
extern int startPsyExecutable(u32 *);
extern int exchangeVideoMode(int);
#else
extern struct EXEC bootExec;
#endif
unsigned int bootReadState = 0;
u_long *bootHeaderBuffer = bootHeaderSector;
u16 bootStripeState = 0x7FFF;

void initBootDisplayAndAudio(BootBuffer *, BootState *);
void initBootItem(BootItem *, int);
void initBootBanner(BootItem *);
void initBootPalette(BootPalette *);
void initBootBar(BootRect *);
void initBootFade(BootRect *);
void scheduleBootPhases(BootState *);
void addBootTask(BootCallback, BootCallback, void *, BootState *, int);
void updateBootBar(BootState *);
void drawBootBar(BootState *);
void runBootUpdates(void);
void runBootDraws(void);
void shutdownBootDevices(BootState *);
u16 advanceBootStripeState(void);
extern s16 SsUtKeyOnV(short, short, short, short, short, short, short, short);
extern int SsUtKeyOffV(s16);

int main(void)
{
    BootState *s = &bootState;
    int i, result, j;
#ifdef REGION_INTERNATIONAL
    /* The loader copies eleven bytes into a 24-byte stack slot. */
    union { BootPath file; char name[24]; } path;
#else
    BootPath path;
#endif
    u8 mode[8];

    ResetCallback();
    while (!CdInit()) {}
    VSync(3);
#ifdef REGION_INTERNATIONAL
    path.file = bootExecutablePath;
#else
    path = bootExecutablePath;
#endif
    mode[0] = 0x80;
    CdControlB(14, mode, 0);
    VSync(3);
#ifdef REGION_INTERNATIONAL
    CdSearchFile(&bootFile, path.name);
    while (bootReadState != 4) {
#else
    CdSearchFile(&bootFile, path.path);
    do {
#endif
        switch (bootReadState) {
        case 0:
            while (!CdControlB(2, (u8 *)&bootFile.pos, 0)) {}
            bootReadState = 1;
            break;
        case 1:
            while (!CdRead(1, bootHeaderBuffer, 0x80)) {}
            bootReadState = 2;
            break;
        case 2:
            result = CdReadSync(1, 0);
            if (result < 0) bootReadState = 0;
            else if (result == 0) bootReadState = 3;
            break;
        case 3:
#ifndef REGION_INTERNATIONAL
            bootExec = ((struct XF_HDR *)bootHeaderBuffer)->exec;
#endif
            bootReadState = 4;
            break;
        }
#ifdef REGION_INTERNATIONAL
    }
#else
    } while (bootReadState != 4);
#endif
    /* International rereads the whole packed file. Japan skips the header sector. */
    bootReadState = 0;
    do {
        switch (bootReadState) {
        case 0:
#ifndef REGION_INTERNATIONAL
            bootFile.pos.sector++;
#endif
            while (!CdControlB(2, (u8 *)&bootFile.pos, 0)) {}
            bootReadState = 1;
            break;
        case 1:
#ifdef REGION_INTERNATIONAL
            while (!CdRead((bootFile.size + 2047) >> 11, (u_long *)bootHeaderBuffer[2], 0x80)) {}
#else
            while (!CdRead((bootFile.size - 2048) / 2048, (u_long *)bootExec.t_addr, 0x80)) {}
#endif
            bootReadState = 2;
            break;
        }
    } while (bootReadState != 2);
    initBootDisplayAndAudio(s->buffers, s);
    clearBootTasks();
    s->bufferIndex = 1;
    s->current = &s->buffers[1];
    s->ot = s->current->ot;
    s->nextPacket = s->current->packets;
    s->frame = 0;
    s->f2EF34 = 0;
    s->fadeComplete = 0;
    s->readComplete = 0;
    s->phase = 0;
    s->phaseChanged = 0;
    for (i = 0; i < 5; i++) initBootItem(&s->items[i], i);
    initBootBanner(s->banners);
    initBootPalette(&s->palette);
    initBootBar(&s->bar);
    initBootFade(&s->fade);
    s->items[0].sprite.x = 147;
    s->items[0].sprite.y = 206;
    s->items[1].sprite.x = s->items[0].sprite.x + s->items[0].sprite.w;
    s->items[1].sprite.y = s->items[0].sprite.y;
    s->banners[0].sprite.x = 320 - s->banners[0].sprite.w / 2;
    s->banners[0].sprite.y = s->items[0].sprite.y - s->banners[0].sprite.h - 15;
    s->items[2].sprite.x = s->items[1].sprite.x + s->items[1].sprite.w;
    s->items[2].sprite.y = s->items[1].sprite.y;
    s->items[3].sprite.x = s->items[2].sprite.x + s->items[2].sprite.w;
    s->items[3].sprite.y = s->items[2].sprite.y;
    s->items[4].sprite.x = s->items[3].sprite.x + s->items[3].sprite.w;
    s->items[4].sprite.y = s->items[3].sprite.y;

    addBootTask(scheduleBootPhases, 0, s, 0, 0);
    addBootTask(updateBootBar, drawBootBar, s, 0, 0);
    /* Poll the transfer while the boot animation runs. */
    for (;;) {
        switch (bootReadState) {
        case 0:
#ifndef REGION_INTERNATIONAL
            bootFile.pos.sector++;
#endif
            while (!CdControlB(2, (u8 *)&bootFile.pos, 0)) {}
            bootReadState = 1;
            break;
        case 1:
#ifdef REGION_INTERNATIONAL
            while (!CdRead((bootFile.size + 2047) >> 11, (u_long *)bootHeaderBuffer[2], 0x80)) {}
#else
            while (!CdRead((bootFile.size - 2048) / 2048, (u_long *)bootExec.t_addr, 0x80)) {}
#endif
            bootReadState = 2;
            break;
        case 2:
            result = CdReadSync(1, 0);
            if (result < 0) bootReadState = 0;
            else if (result == 0) bootReadState = 4;
            break;
        }
        if (bootReadState == 4) s->readComplete = 1;
        if (s->current == s->buffers) s->current = &s->buffers[1];
        else s->current = s->buffers;
        s->bufferIndex ^= 1;
        s->ot = s->current->ot;
        s->nextPacket = s->current->packets;
        s->items[0].stripeLimit = 100;
        s->items[0].stripe23 = (advanceBootStripeState() * s->items[0].stripeLimit / 32767);
        if (s->items[0].stripe23 < -100) s->items[0].stripe23 = -100;
        if (s->items[0].stripe23 > 100) s->items[0].stripe23 = 100;
        s->items[0].stripe01 = -(advanceBootStripeState() * s->items[0].stripeLimit / 32767);
        if (s->items[0].stripe01 < -100) s->items[0].stripe01 = -100;
        if (s->items[0].stripe01 > 100) s->items[0].stripe01 = 100;

        for (j = 1; j < 5; j++) {
            s->items[j].stripe23 = s->items[0].stripe23;
            s->items[j].stripe01 = s->items[0].stripe01;
        }
        if (s->frame == 1)
            s->audio.voices[0] = SsUtKeyOnV(0, s->audio.vabId, 0, 0, s->audio.note, s->audio.fine, 127, 127);
        if (s->frame == 115) {
            s->audio.voices[1] = SsUtKeyOnV(1, s->audio.vabId, 0, 1, s->audio.note, s->audio.fine, 127, 127);
            s->audio.voices[2] = SsUtKeyOnV(2, s->audio.vabId, 0, 2, s->audio.note, s->audio.fine, 127, 127);
        }
        if (s->fadeComplete == 1 && s->readComplete == 1) {
            SsUtKeyOffV(s->audio.voices[0]);
            SsUtKeyOffV(s->audio.voices[1]);
            SsUtKeyOffV(s->audio.voices[2]);
            break;
        }
        ClearOTagR((u_long *)s->ot, 8);
        runBootUpdates();
        runBootDraws();
#ifdef REGION_INTERNATIONAL
        if (s->frame % 5 != 4)
#endif
        {
            DrawSync(0);
            VSync(0);
            PutDispEnv(&s->current->display);
            PutDrawEnv(&s->current->draw);
            DrawOTag((u_long *)&s->ot[7]);
        }
        s->frame++;
    }
#ifdef REGION_INTERNATIONAL
    finishBootDisplay();
    shutdownBootDevices(s);
    startPsyExecutable((u32 *)bootHeaderBuffer[2]);
    return runBootFallback(bootFallbackPath);
#else
    shutdownBootDevices(s);
    bootExec.s_addr = 0x801FFFF0;
    bootExec.s_size = 0;
    FlushCache();
    EnterCriticalSection();
    return Exec(&bootExec, 1, 0);
#endif
}

void removeBootTask(BootCallback, BootCallback, void *, BootState *, int);
void updateBootItem(BootItem *, BootState *);
void drawBootItem(BootItem *, BootState *);
void brightenBootBanner(BootItem *, BootState *);
void drawBootBanner(BootItem *, BootState *);
void updateBootFade(BootState *);
void drawBootFade(BootState *);

void scheduleBootPhases(BootState *state)
{
    if (state->frame == bootPhaseFrames[0]) {
        state->phaseChanged = 1;
        state->phase = 1;
    }
    if (state->frame == bootPhaseFrames[1]) {
        state->phaseChanged = 1;
        state->phase = 2;
    }
    if (state->frame == bootPhaseFrames[2]) {
        state->phaseChanged = 1;
        state->phase = 3;
    }

    if (state->phaseChanged == 1 && state->phase == 1) {
        removeBootTask(updateBootBar, drawBootBar, state, 0, 0);
        addBootTask(updateBootItem, drawBootItem, &state->items[0], state, 0);
        addBootTask(updateBootItem, drawBootItem, &state->items[1], state, 0);
        addBootTask(updateBootItem, drawBootItem, &state->items[2], state, 0);
        addBootTask(updateBootItem, drawBootItem, &state->items[3], state, 0);
        addBootTask(updateBootItem, drawBootItem, &state->items[4], state, 0);
        state->phaseChanged = 0;
    }
    if (state->phaseChanged == 1 && state->phase == 2) {
        addBootTask(brightenBootBanner, drawBootBanner, &state->banners[0], state, 0);
        state->phaseChanged = 0;
    }
    if (state->phaseChanged == 1 && state->phase == 3) {
        addBootTask(updateBootFade, drawBootFade, state, 0, 0);
        state->phaseChanged = 0;
    }
}

extern u8 bootVabHeader[], bootVabSamples[];
extern void SsInit(void);
extern void SsSetTickMode(long);
extern short SsVabOpenHead(u8 *, short);
extern int SsVabTransBody(u8 *, short);
extern short SsVabTransCompleted(short);
extern void SsStart(void);
extern void SsSetMVol(short, short);
extern void SsSetSerialAttr(signed char, signed char, signed char);
extern void SsSetSerialVol(signed char, short, short);

void initBootDisplayAndAudio(BootBuffer *buffers, BootState *state)
{
    RECT rect;
    BootAudio *audio;

#ifdef REGION_EUR
    exchangeVideoMode(1);
#endif
    ResetGraph(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 255, 255, 255);
    SetDefDrawEnv(&buffers[0].draw, 0, 0, 640, 480);
    SetDefDispEnv(&buffers[0].display, 0, 0, 640, 480);
    SetDefDrawEnv(&buffers[1].draw, 0, 0, 640, 480);
    SetDefDispEnv(&buffers[1].display, 0, 0, 640, 480);
    buffers[0].draw.dfe = 0;
    buffers[1].draw.dfe = 0;
    buffers[0].display.isinter = 1;
    buffers[1].display.isinter = 1;
#ifdef REGION_EUR
    buffers[0].display.screen.y = 24;
    buffers[1].display.screen.y = 24;
#endif
    buffers[0].display.screen.x = 0;
#ifndef REGION_INTERNATIONAL
    buffers[0].display.screen.y = 0;
#endif
    buffers[1].display.screen.x = 0;
#ifndef REGION_INTERNATIONAL
    buffers[1].display.screen.y = 0;
#endif
    rect.x = 0;
    rect.y = 0;
    rect.w = 640;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    buffers[0].draw.isbg = 1;
    buffers[0].draw.r0 = 0;
    buffers[0].draw.g0 = 0;
    buffers[0].draw.b0 = 0;
    buffers[1].draw.isbg = 1;
    buffers[1].draw.r0 = 0;
    buffers[1].draw.g0 = 0;
    buffers[1].draw.b0 = 0;
    SetDispMask(1);

    audio = &state->audio;
    audio->masterVolume = 127;
    SsInit();
    SsSetTickMode(1);
    audio->vabId = SsVabOpenHead(bootVabHeader, -1);
    if ((short)SsVabTransBody(bootVabSamples, audio->vabId) != audio->vabId)
        return;
    SsVabTransCompleted(1);
    SsStart();
    SsSetMVol(audio->masterVolume, audio->masterVolume);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 127, 127);
    audio->f4 = 0;
    audio->fine = 0;
    audio->note = 64;
    audio->fA = 64;
}

u16 advanceBootStripeState(void)
{
    u16 v = bootStripeState;
    u16 bit = v & 1;

    bootStripeState = ((s16)v >> 1) | (bit << 14);
    bootStripeState ^= bit << 3;
    return bootStripeState;
}

void shutdownBootDevices(BootState *state)
{
    BootAudio *audio = &state->audio;

    SpuSetTransferStartAddr(0x1010);
    SpuWrite0(0x7D000);
    clearBootTasks();
    DrawSync(0);
    VSyncCallback(0);
    SsVabClose(audio->vabId);
    SpuQuit();
    CdFlush();
    ResetGraph(3);
    PadStopCom();
    StopCallback();
}

#ifdef REGION_INTERNATIONAL
#include "international/psy.inc"
#include "international/boot_end.inc"
#endif

void clearBootTasks(void)
{
    int i;

    for (i = 0; i < 1000; i++) {
        bootTasks[i].update = 0;
        bootTasks[i].draw = 0;
        bootTasks[i].a0 = 0;
        bootTasks[i].a1 = 0;
        bootTasks[i].a2 = 0;
    }
}

void addBootTask(BootCallback update, BootCallback draw, void *a0, BootState *a1, int a2)
{
    BootTask *p;
    int i;

    p = bootTasks;
    for (i = 0; i < 1000; p++, i++) {
        if (p->update != 0)
            continue;
        if (p->draw != 0)
            continue;
        p->update = update;
        p->draw = draw;
        p->a0 = a0;
        p->a1 = a1;
        p->a2 = a2;
        return;
    }
}

void removeBootTask(BootCallback update, BootCallback draw, void *a0, BootState *a1, int a2)
{
    BootTask *p;
    int i;

    p = bootTasks;
    i = 0;
    do {
        if (p->update == update && p->draw == draw &&
            p->a0 == a0 && p->a1 == a1 && p->a2 == a2) {
            p->update = 0;
            p->draw = 0;
            p->a0 = 0;
            p->a1 = 0;
            p->a2 = 0;
            return;
        }
        p++;
        i++;
    } while (i < 1000);
}

void runBootUpdates(void)
{
    BootTask *p = bootTasks;
    int i;

    for (i = 0; i < 1000; i++) {
        BootCallback f;
        f = p->update;
        if (f) {
            if (p->a0) goto L294; /* FAKE(goto): the dispatch on argument count is a chain of labels */
            if (p->a1) goto L2D0;
            if (p->a2) goto L294;
            f();
            goto end_if;
        L294:
            if (p->a1) goto L2D0;
            if (p->a2) goto L300;
            {
                void (*g)(BootState *) = p->update;
                g(p->a0);
            }
            goto end_if;
        L2D0:
            if (p->a2) goto L300;
            {
                void (*g)(BootItem *, BootState *) = p->update;
                g(p->a0, p->a1);
            }
            goto end_if;
        L300:
            {
                void (*g)(void *, BootState *, int) = p->update;
                g(p->a0, p->a1, p->a2);
            }
        end_if:
            ;
        }
        p++;
    }
}

void runBootDraws(void)
{
    BootTask *p = bootTasks;
    int i;

    for (i = 0; i < 1000; i++) {
        BootCallback f;
        f = p->draw;
        if (f) {
            if (p->a0) goto L294; /* FAKE(goto): the dispatch on argument count is a chain of labels */
            if (p->a1) goto L2D0;
            if (p->a2) goto L294;
            f();
            goto end_if;
        L294:
            if (p->a1) goto L2D0;
            if (p->a2) goto L300;
            {
                void (*g)(BootState *) = p->draw;
                g(p->a0);
            }
            goto end_if;
        L2D0:
            if (p->a2) goto L300;
            {
                void (*g)(BootItem *, BootState *) = p->draw;
                g(p->a0, p->a1);
            }
            goto end_if;
        L300:
            {
                void (*g)(void *, BootState *, int) = p->draw;
                g(p->a0, p->a1, p->a2);
            }
        end_if:
            ;
        }
        p++;
    }
}

extern int bootHeightTargets[], bootHeightSteps[], bootCurveTargets[], bootCurveSteps[];
extern int bootStripeStart[], bootStripeDuration[], bootPaletteFrames[];

void updateBootItem(BootItem *item, BootState *state)
{
    BootPalette *palette = &state->palette;
    int frame = state->frame;
    int count, i;

    if (item->heightPhase == 0) {
        if (item->drawHeight < bootHeightTargets[0])
            item->drawHeight += bootHeightSteps[0];
        else if (item->drawHeight < bootHeightTargets[1])
            item->drawHeight += bootHeightSteps[1];
        else if (item->drawHeight < bootHeightTargets[2])
            item->drawHeight += bootHeightSteps[2];
        if (item->drawHeight == bootHeightTargets[2])
            item->heightPhase = 1;
    }
    if (item->heightPhase == 1) {
        if (item->drawHeight > bootHeightTargets[3])
            item->drawHeight += bootHeightSteps[3];
        if (item->drawHeight > bootHeightTargets[4] && !(frame & 3))
            item->drawHeight += bootHeightSteps[4];
        if (item->drawHeight == bootHeightTargets[4])
            item->heightPhase = 2;
    }

    if (frame < bootPaletteFrames[0])
        item->sprite.clut = palette->ids[0];
    else if (frame < bootPaletteFrames[1])
        item->sprite.clut = palette->ids[1];
    else if (frame < bootPaletteFrames[2])
        item->sprite.clut = palette->ids[2];
    else if (frame < bootPaletteFrames[3])
        item->sprite.clut = palette->ids[3];
    else if (frame < bootPaletteFrames[4])
        item->sprite.clut = palette->ids[4];
    else if (frame < bootPaletteFrames[5])
        item->sprite.clut = palette->ids[5];
    else if (frame < bootPaletteFrames[6])
        item->sprite.clut = palette->ids[6];
    else if (frame < bootPaletteFrames[7])
        item->sprite.clut = palette->ids[7];
    else if (frame < bootPaletteFrames[8])
        item->sprite.clut = palette->ids[8];
    else
        item->sprite.clut = palette->ids[9];

    if (item->curvePhase == 0) {
        if (item->curve > bootCurveTargets[0])
            item->curve += bootCurveSteps[0];
        if (item->curve == bootCurveTargets[0])
            item->curvePhase = 1;
    }

    if (item->curvePhase == 1) {
        if (item->curve < bootCurveTargets[1])
            item->curve += bootCurveSteps[1];
        if (item->curve == bootCurveTargets[1])
            item->curvePhase = 2;
    }

    if (item->curvePhase == 2) {
        if (item->curve > bootCurveTargets[2])
            item->curve += bootCurveSteps[2];
        if (item->curve == bootCurveTargets[2])
            item->curvePhase = 3;
    }

    if (item->curvePhase == 3) {
        if (item->curve < bootCurveTargets[3])
            item->curve += bootCurveSteps[3];
        if (item->curve == bootCurveTargets[3])
            item->curvePhase = 6;
    }
    if (item->sprite.h < item->drawHeight)
        count = item->drawHeight;
    else
        count = item->sprite.h;
    for (i = 0; i < count; i++) {
        item->rows[i] = item->curve * i * i / ((item->sprite.h / 2) * (item->sprite.h / 2)) - item->curve;
        if (frame >= bootStripeStart[0] && frame < bootStripeStart[0] + bootStripeDuration[0]) {
            if (i % 4 == 0 || i % 4 == 1)
                item->rows[i] += item->stripe01;
            else
                item->rows[i] += item->stripe23;
        }
    }

    if (frame == bootPaletteFrames[0] + 1 || frame == bootPaletteFrames[0] + 2)
        item->sprite.y = 350;
    else if (frame == bootPaletteFrames[0] + 5 || frame == bootPaletteFrames[0] + 6)
        item->sprite.y = 66;
    else
        item->sprite.y = 200;
}

#ifndef REGION_INTERNATIONAL
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/boot_menu", bootItemImages);
#endif

void drawBootItem(BootItem *item, BootState *state)
{
    int repeats = 0;
    /* Mark consumed rows in a private copy for this draw only. */
    BootRowOrder order = bootRowOrder;
    u32 *p = state->nextPacket;
    u32 *ot = state->ot;
    int y = item->sprite.h / 2 - item->drawHeight / 2;
    int offset = 0;
    int i, j, row, height;
    u32 high;

    if (y < 0)
        offset = -y;
    row = 0;
    height = item->drawHeight;
    for (i = 0; i < height; i++) {
        int dy = y + i;
        int x;
        u16 u, v;

        if (height > item->sprite.h) {
            int limit = height - item->sprite.h;
            for (j = 0; j < limit; j++, limit = item->drawHeight - item->sprite.h) {
                if (i - repeats == order.row[j] + 1) {
                    row = order.row[j];
                    order.row[j] = 0xFE;
                    repeats++;
                    break;
                }
            }
        }

        p[1] = ((item->sprite.b << 16) | (item->sprite.g << 8) | item->sprite.r) | 0x2C000000;
        x = item->sprite.x + item->rows[dy + offset];
        p[2] = ((u32)(item->sprite.y + dy) << 16) | x;
        high = (u32)item->sprite.clut << 16;
        v = (item->sprite.v + row) << 8;
        u = item->sprite.u;
        p[3] = high | v | u;

        x = item->sprite.x + item->sprite.w + item->rows[dy + offset];
        p[4] = ((u32)(item->sprite.y + dy) << 16) | x;
        high = (u32)item->sprite.tpage << 16;
        u = item->sprite.u + item->sprite.uw;
        v = (item->sprite.v + row) << 8;
        p[5] = high | v | u;

        x = item->sprite.x + item->rows[dy + offset];
        p[6] = ((u32)(item->sprite.y + dy + 1) << 16) | x;
        u = item->sprite.u;
        v = (item->sprite.v + row + 1) << 8;
        p[7] = v | u;

        x = item->sprite.x + item->sprite.w + item->rows[dy + offset];
        p[8] = ((u32)(item->sprite.y + dy + 1) << 16) | x;
        u = item->sprite.u + item->sprite.uw;
        v = (item->sprite.v + row + 1) << 8;
        p[9] = v | u;

        p[0] = ot[1] | 0x09000000;
        ot[1] = ((unsigned)p << 8) >> 8;
        p += 10;
        row++;
        height = item->drawHeight;
    }
    state->nextPacket = p;
}

extern u_long *bootItemPixels[];
extern int bootItemX[], bootItemY[], bootItemWordWidths[], bootItemHeights[];
extern int bootItemPixelWidths[], bootItemPixelHeights[];
#ifdef REGION_INTERNATIONAL
extern int bootInitialDrawHeight, bootInitialCurve;
#else
int bootInitialDrawHeight, bootInitialCurve;
#endif

void initBootItem(BootItem *item, int index)
{
    RECT rect;
    int pageX, pageY, i;

    rect.x = bootItemX[index];
    rect.y = bootItemY[index];
    rect.w = bootItemWordWidths[index];
    rect.h = bootItemHeights[index];
    LoadImage(&rect, bootItemPixels[index]);
    DrawSync(0);
    pageX = bootItemX[index] / 64 * 64;
    pageY = bootItemY[index] / 256 * 256;
    item->sprite.tpage = getTPage(0, 0, pageX, pageY);
    item->sprite.w = bootItemPixelWidths[index];
    item->sprite.h = bootItemPixelHeights[index];
    item->sprite.u = (bootItemX[index] - pageX) * 4;
    item->sprite.v = bootItemY[index] - pageY;
    item->sprite.uw = bootItemPixelWidths[index];
    item->sprite.vh = bootItemPixelHeights[index];
    item->drawHeight = bootInitialDrawHeight;
    item->heightPhase = 0;
    item->curve = bootInitialCurve;
    item->curvePhase = 0;
    item->sprite.r = 128;
    item->sprite.g = 128;
    item->sprite.b = 128;
    for (i = 99; i >= 0; i--)
        item->rows[i] = 0;
}

#ifndef REGION_INTERNATIONAL
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/boot_menu", bootPalettePixels);
#endif

extern u_long bootPalettePixels[];
#ifdef REGION_INTERNATIONAL
extern int bootPaletteX, bootPaletteY;
#else
int bootPaletteX, bootPaletteY;
#endif

void initBootPalette(BootPalette *palette)
{
    RECT rect;
    int i;

    palette->count = 10;
    rect.x = bootPaletteX;
    rect.y = bootPaletteY;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, bootPalettePixels);
    DrawSync(0);
    for (i = 0; i < palette->count; i++) {
        palette->ids[i] = getClut(bootPaletteX + i * 16, bootPaletteY);
    }
}

void brightenBootBanner(BootItem *item, BootState *state)
{
    Spr *s = &item->sprite;

    if ((s8)s->r >= 0) {
        s->r += 2;
        s->g += 2;
        s->b += 2;
    }
}

void drawBootBanner(BootItem *item, BootState *state)
{
    Spr *s = &item->sprite;
    unsigned *p = state->nextPacket;
    unsigned *ot = state->ot;

    p[1] = ((s->b << 16) | (s->g << 8) | s->r) | 0x2C000000;
    p[2] = (s->y << 16) | s->x;
    p[3] = (s->clut << 16) | (s->v << 8) | s->u;
    p[4] = (s->y << 16) | (s->x + s->w);
    p[5] = (s->tpage << 16) | (s->v << 8) | (s->u + s->uw - 1);
    p[6] = ((s->y + s->h) << 16) | s->x;
    p[7] = ((s->v + s->vh - 1) << 8) | s->u;
    p[8] = ((s->y + s->h) << 16) | (s->x + s->w);
    p[9] = ((s->v + s->vh - 1) << 8) | (s->u + s->uw - 1);
    p[0] = ot[1] | 0x09000000;
    ot[1] = ((unsigned)p << 8) >> 8;
    state->nextPacket = p + 10;
}

#ifndef REGION_INTERNATIONAL
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/boot_menu", bootBannerPalette);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/boot_menu", bootBannerPixels);
#endif

extern u_long bootBannerPixels[], bootBannerPalette[];
#ifdef REGION_INTERNATIONAL
extern int bootBannerWidth, bootBannerHeight, bootBannerWordWidth, bootBannerRows;
extern int bootBannerX, bootBannerY, bootBannerClutX, bootBannerClutY;
#else
int bootBannerWidth, bootBannerHeight, bootBannerWordWidth, bootBannerRows;
int bootBannerX, bootBannerY, bootBannerClutX, bootBannerClutY;
#endif

void initBootBanner(BootItem *item)
{
    RECT rect;
    int pageX, pageY, i;

    rect.x = bootBannerX;
    rect.y = bootBannerY;
    rect.w = bootBannerWordWidth;
    rect.h = bootBannerRows;
    LoadImage(&rect, bootBannerPixels);
    DrawSync(0);
    rect.x = bootBannerClutX;
    rect.y = bootBannerClutY;
    rect.w = 16;
    rect.h = 1;
    LoadImage(&rect, bootBannerPalette);
    DrawSync(0);

    pageX = bootBannerX / 64 * 64;
    pageY = bootBannerY / 256 * 256;
    item->sprite.tpage = getTPage(0, 0, pageX, pageY);
    item->sprite.clut = getClut(bootBannerClutX, bootBannerClutY);
    item->sprite.w = bootBannerWidth;
    item->sprite.h = bootBannerHeight;
    item->sprite.u = (bootBannerX - pageX) * 4;
    item->sprite.v = bootBannerY - pageY;
    item->sprite.uw = bootBannerWidth;
    item->sprite.vh = bootBannerHeight;
    item->drawHeight = bootInitialDrawHeight;
    item->heightPhase = 0;
    item->curve = bootInitialCurve;
    item->curvePhase = 0;
    item->sprite.r = 0;
    item->sprite.g = 0;
    item->sprite.b = 0;
    for (i = 99; i >= 0; i--)
        item->rows[i] = 0;
}

void updateBootBar(BootState *state)
{
    BootRect *p = &state->bar;

    if (state->frame != bootPhaseFrames[0] - 1)
        return;

    p->x -= 0x32;
    p->y += 0x1E;
    p->w += 0x64;
}

void drawBootBar(BootState *state)
{
    BootRect *p = &state->bar;
    u32 *pr = state->nextPacket;
    u32 *ot = state->ot;

    *(u32 *)(pr + 1) = ((p->b << 16) | (p->g << 8) | p->r) | 0x28000000;
    *(u32 *)(pr + 2) = (p->y << 16) | p->x;
    *(u32 *)(pr + 3) = (p->y << 16) | (p->x + p->w);
    *(u32 *)(pr + 4) = ((p->y + p->h) << 16) | p->x;
    *(u32 *)(pr + 5) = ((p->y + p->h) << 16) | (p->x + p->w);
    *(u32 *)(pr + 0) = 0x05000000 | *(u32 *)(ot + 1);
    *(u32 *)(ot + 1) = ((u32)pr << 8) >> 8;
    state->nextPacket = pr + 6;
}

void initBootBar(BootRect *p)
{
    p->x = 70;
    p->y = 150;
    p->w = 500;
    p->h = 2;
    p->r = 255;
    p->g = 240;
    p->b = 240;
    p->fC = 0;
}

void updateBootFade(BootState *state)
{
    BootRect *p = &state->fade;
    unsigned char c = p->r;

    if (c < 0xFE) {
        p->r = c + 2;
        p->g += 2;
        p->b += 2;
    } else if (c == 0xFE) {
        p->r = c + 1;
        p->g += 1;
        p->b += 1;
    }

    if (state->fadeComplete == 0 && p->r == 0xFF) {
        state->fadeComplete = 1;
    }
}

void drawBootFade(BootState *state)
{
    BootRect *fade = &state->fade;
    u32 *pr = state->nextPacket;
    u32 *ot = state->ot;

    pr[1] = (fade->b << 16) | (fade->g << 8) | fade->r | 0x62000000;
    pr[2] = (fade->y << 16) | fade->x;
    pr[3] = (fade->h << 16) | fade->w;
    pr[0] = ot[0] | 0x03000000;
    ot[0] = ((u32)pr << 8) >> 8;
    state->nextPacket = pr + 4;
    setlen(state->nextPacket, 1);
    state->nextPacket[1] = 0xE1000240;
    addPrim(ot, state->nextPacket);
    state->nextPacket += 2;
}

void initBootFade(BootRect *p)
{
    p->x = 0;
    p->y = 0;
    p->w = 640;
    p->h = 480;
    p->r = 0;
    p->g = 0;
    p->b = 0;
    p->fC = 0;
}
