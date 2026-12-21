#include "common.h"
#include "psyq/libgpu.h"

extern unsigned int SpuSetTransferStartAddr(unsigned int);
extern void SpuWrite0(int);
extern void clearBootTasks(void);
extern int VSyncCallback(void(*a)(void));
extern void SsVabClose(short);
extern void SpuQuit(void);
extern void CdFlush(void);
extern void PadStopCom(void);
extern int StopCallback(void);
extern const int bootPhaseFrames[];

typedef struct {
    short x, y;
    unsigned short w, h;
    unsigned char r, g, b, pad;
    unsigned short u, v, uw, vh;
    unsigned short tpage, clut;
} Spr;

/* main alternates buffers at offsets 0 and 0x17790. ClearOTagR
   clears the eight links just before the packet area. */
typedef struct {
    DRAWENV draw;
    DISPENV display;
    u32 ot[8];
    u32 packets[24000];
} BootBuffer;

typedef struct {
    Spr sprite;
    s16 rows[100];
    int drawHeight, heightPhase, curve, curvePhase;
    int fF0, stripe23, stripe01;
} BootItem;

typedef struct {
    short x, y;
    u16 w, h;
    u8 r, g, b, pad;
    int fC;
} BootRect;

typedef struct {
    s16 masterVolume, vabId;
    s16 f4, f6, f8, fA;
    u8 padC[0x68];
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
    int f2EF3C;
    BootItem items[5];
    BootItem f2F42C[2];
    BootPalette palette;
    BootRect bar;
    BootRect fade;
    BootAudio audio;
    int phase;
    int phaseChanged;
    u8 f2F6EC[4]; /* Extent to the callback array. */
} BootState;

/* Check target offsets even when a field is only accessed from assembly.
   This storage is cleared at startup, outside the verified image. */
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(BootItem) == 0xFC, "boot item stride");
_Static_assert(__builtin_offsetof(BootItem, rows) == 0x18, "row offsets");
_Static_assert(__builtin_offsetof(BootState, palette) == 0x2F624, "palette state");
_Static_assert(__builtin_offsetof(BootPalette, count) == 0x28, "palette count");
_Static_assert(sizeof(BootBuffer) == 0x17790, "boot buffer stride");
_Static_assert(__builtin_offsetof(BootState, nextPacket) == 0x2EF2C, "packet cursor");
_Static_assert(__builtin_offsetof(BootState, bar) == 0x2F650, "bar position");
_Static_assert(__builtin_offsetof(BootState, phaseChanged) == 0x2F6E8, "phase flag");
_Static_assert(sizeof(BootState) == 0x2F6F0, "boot state extent");
#endif

/* Each pass invokes one of the two callbacks with up to three arguments. */
typedef void (*BootCallback)(); /* PROTO: callbacks take zero through three arguments. */
typedef struct {
    BootCallback update, draw;
    int a0, a1, a2;
} BootTask;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(BootTask) == 0x14, "callback stride");
#endif

/* main passes this same storage to both display setup and the task loop. */
static BootState D_801957F0;
static BootTask D_801C4EE0[1000];

u16 D_80194F48;

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", main);

void addBootTask(BootCallback, BootCallback, int, int, int);
void removeBootTask(BootCallback, BootCallback, int, int, int);
void updateBootBar(BootState *);
void drawBootBar(BootState *);
void updateBootItem(BootItem *, BootState *);
void drawBootItem(BootItem *, BootState *);
void brightenBootBanner(char *);
void drawBootBanner(Spr *, BootState *);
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
        removeBootTask(updateBootBar, drawBootBar, (int)state, 0, 0);
        addBootTask(updateBootItem, drawBootItem, (int)&state->items[0], (int)state, 0);
        addBootTask(updateBootItem, drawBootItem, (int)&state->items[1], (int)state, 0);
        addBootTask(updateBootItem, drawBootItem, (int)&state->items[2], (int)state, 0);
        addBootTask(updateBootItem, drawBootItem, (int)&state->items[3], (int)state, 0);
        addBootTask(updateBootItem, drawBootItem, (int)&state->items[4], (int)state, 0);
        state->phaseChanged = 0;
    }
    if (state->phaseChanged == 1 && state->phase == 2) {
        addBootTask(brightenBootBanner, drawBootBanner, (int)&state->f2F42C[0], (int)state, 0);
        state->phaseChanged = 0;
    }
    if (state->phaseChanged == 1 && state->phase == 3) {
        addBootTask(updateBootFade, drawBootFade, (int)state, 0, 0);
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
    buffers[0].display.screen.x = 0;
    buffers[0].display.screen.y = 0;
    buffers[1].display.screen.x = 0;
    buffers[1].display.screen.y = 0;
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
    audio->f6 = 0;
    audio->f8 = 64;
    audio->fA = 64;
}

u16 func_80124030(void)
{
    u16 v = D_80194F48;
    u16 bit = v & 1;

    D_80194F48 = ((s16)v >> 1) | (bit << 14);
    D_80194F48 ^= bit << 3;
    return D_80194F48;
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

void clearBootTasks(void)
{
    int i;

    for (i = 0; i < 1000; i++) {
        D_801C4EE0[i].update = 0;
        D_801C4EE0[i].draw = 0;
        D_801C4EE0[i].a0 = 0;
        D_801C4EE0[i].a1 = 0;
        D_801C4EE0[i].a2 = 0;
    }
}

void addBootTask(BootCallback update, BootCallback draw, int a0, int a1, int a2)
{
    BootTask *p;
    int i;

    p = D_801C4EE0;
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

void removeBootTask(BootCallback update, BootCallback draw, int a0, int a1, int a2)
{
    BootTask *p;
    int i;

    p = D_801C4EE0;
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
    BootTask *p = D_801C4EE0;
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
                int a0;
                BootCallback g;
                a0 = p->a0;
                g = p->update;
                g(a0);
            }
            goto end_if;
        L2D0:
            if (p->a2) goto L300;
            {
                int a0, a1;
                BootCallback g;
                a0 = p->a0;
                a1 = p->a1;
                g = p->update;
                g(a0, a1);
            }
            goto end_if;
        L300:
            {
                int a0, a1;
                BootCallback g;
                a0 = p->a0;
                a1 = p->a1;
                g = p->update;
                g(a0, a1, p->a2);
            }
        end_if:
            ;
        }
        p++;
    }
}

void runBootDraws(void)
{
    BootTask *p = D_801C4EE0;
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
                int a0;
                BootCallback g;
                a0 = p->a0;
                g = p->draw;
                g(a0);
            }
            goto end_if;
        L2D0:
            if (p->a2) goto L300;
            {
                int a0, a1;
                BootCallback g;
                a0 = p->a0;
                a1 = p->a1;
                g = p->draw;
                g(a0, a1);
            }
            goto end_if;
        L300:
            {
                int a0, a1;
                BootCallback g;
                a0 = p->a0;
                a1 = p->a1;
                g = p->draw;
                g(a0, a1, p->a2);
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

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", bootRowOrder);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", bootItemImages);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", drawBootItem);

extern u_long *bootItemPixels[];
extern int bootItemX[], bootItemY[], bootItemWordWidths[], bootItemHeights[];
extern int bootItemPixelWidths[], bootItemPixelHeights[];
int D_80194F50, D_80194F58;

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
    item->drawHeight = D_80194F50;
    item->heightPhase = 0;
    item->curve = D_80194F58;
    item->curvePhase = 0;
    item->sprite.r = 128;
    item->sprite.g = 128;
    item->sprite.b = 128;
    for (i = 99; i >= 0; i--)
        item->rows[i] = 0;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", bootPalettePixels);

extern u_long bootPalettePixels[];
int bootPaletteX, bootPaletteY;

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

void brightenBootBanner(char *p)
{
    if (*(signed char *)(p + 8) >= 0)
    {
        *(unsigned char *)(p + 8) = *(unsigned char *)(p + 8) + 2;
        *(unsigned char *)(p + 9) = *(unsigned char *)(p + 9) + 2;
        *(unsigned char *)(p + 10) = *(unsigned char *)(p + 10) + 2;
    }
}

void drawBootBanner(Spr *s, BootState *state)
{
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

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", bootBannerPalette);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", bootBannerPixels);

extern u_long bootBannerPixels[], bootBannerPalette[];
int bootBannerWidth, bootBannerHeight, bootBannerWordWidth, bootBannerRows;
int bootBannerX, bootBannerY, bootBannerClutX, bootBannerClutY;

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
    item->drawHeight = D_80194F50;
    item->heightPhase = 0;
    item->curve = D_80194F58;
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

void func_8012539C(short *a0)
{
    a0[0] = 0x46;
    a0[1] = 0x96;
    a0[2] = 0x1F4;
    a0[3] = 2;
    *(unsigned char *)&a0[4] = 0xFF;
    ((unsigned char *)a0)[9] = 0xF0;
    ((unsigned char *)a0)[10] = 0xF0;
    *(int *)&a0[6] = 0;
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

void func_80125578(short *a0)
{
    a0[0] = 0;
    a0[1] = 0;
    a0[2] = 0x280;
    a0[3] = 0x1E0;
    *(unsigned char *)&a0[4] = 0;
    *((unsigned char *)&a0[4] + 1) = 0;
    *((unsigned char *)&a0[4] + 2) = 0;
    *(int *)&a0[6] = 0;
}
