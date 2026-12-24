#include "common.h"
#include "ace3/game_frame.h"
#include "ace3/scenes.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libgte.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

Unk800BCB84 *D_800BCB84;

/* Used by this file alone; defined in another. */
extern char D_80010000[];
extern PadModeRecord padModeRecords[2];

typedef struct {
    DRAWENV draw[3];
    DISPENV display[3];
    Unk800BCE48 control;
    GameFrame frames[2];
    Unk800BCE60 state;
    u8 pad3278[0x54];
    Unk800BCE50 scene;
    u8 pad3344[4];
} GameDisplay;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Unk800BCE60, frameCounter) == 0x28, "frame counter");
_Static_assert(__builtin_offsetof(Unk800BCE60, sceneIndex) == 0x2C, "scene index");
_Static_assert(__builtin_offsetof(Unk800BCE60, padInput) == 0x50, "pad input");
_Static_assert(__builtin_offsetof(Unk800BCE60, input) == 0x120, "axis input");
_Static_assert(sizeof(GameFrame) == 0x1014, "frame stride");
_Static_assert(__builtin_offsetof(GameDisplay, control) == 0x150, "control");
_Static_assert(__builtin_offsetof(GameDisplay, frames) == 0x1D8, "frames");
_Static_assert(__builtin_offsetof(GameDisplay, state) == 0x2200, "state");
_Static_assert(__builtin_offsetof(GameDisplay, scene) == 0x32CC, "scene");
_Static_assert(__builtin_offsetof(GameDisplay, scene.f70) == 0x333C, "pending transition");
_Static_assert(__builtin_offsetof(GameDisplay, scene.f74) == 0x3340, "pending argument");
_Static_assert(sizeof(GameDisplay) == 0x3348, "display extent");
#endif

static GameDisplay gameDisplay;
GameFrame *gameFrames;

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800257E8", D_80010000);

/* Resident scene load address. Only the address of the linker symbol is used. */
extern char ace3_VRAM;
extern void *D_800CBFB8; /* The initial heap starts at the pad patch record. */
Unk800BCE48 *D_800BCE48;
Unk800BCE50 *D_800BCE50;
void resetResidentArena(s32 address);

void func_800257E8(void)
{
    GameDisplay *d = &gameDisplay;
    Unk800BCE48 *control;
    Unk800BCE60 *state;

    D_800BCE48 = &d->control;
    D_800BCE60 = &d->state;
    D_800BCE50 = &d->scene;
    SetDefDrawEnv(&d->draw[0], 0, 0, 320, 240);
    SetDefDispEnv(&d->display[0], 0, 256, 320, 240);
    SetDefDrawEnv(&d->draw[1], 0, 256, 320, 240);
    SetDefDispEnv(&d->display[1], 0, 0, 320, 240);
    SetDefDrawEnv(&d->draw[2], 0, 0, 320, 480);
    SetDefDispEnv(&d->display[2], 0, 0, 320, 480);
    d->display[2].isinter = 1;
    d->draw[0].r0 = 4;
    d->draw[0].g0 = 56;
    d->draw[0].b0 = 72;
    d->draw[1].r0 = 4;
    d->draw[1].g0 = 56;
    d->draw[1].b0 = 72;
    d->draw[2].r0 = 4;
    d->draw[2].g0 = 56;
    d->draw[2].b0 = 72;
    d->draw[0].isbg = 0;
    d->draw[1].isbg = 0;
    d->draw[2].isbg = 0;
    d->display[0].screen.x = -2;
    d->display[0].screen.y = 0;

    control = D_800BCE48;
    control->f0 = 0;
    control->f4 = 0;
    control->screenX = d->display[0].screen.x;
    control->screenY = d->display[0].screen.y;
    gameFrames = d->frames;
    control->f10 = 0;
    control->f14 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;

    D_800BCE60->f0 = 0;
    D_800BCE60->assetReadPending = 0;
    D_800BCE60->f4 = 0;
    D_800BCE60->f20 = 0;
    D_800BCE60->overlay = -1;
    D_800BCE60->loadedOverlay = -1;
    D_800BCE60->loadAddress = (s32)&ace3_VRAM;
    D_800BCE60->heapStart = (s32)&D_800CBFB8;
    D_800BCE60->f24 = 0;
    D_800BCE60->frameCounter = 0;
    D_800BCE60->sceneIndex = 0;
    D_800BCE60->sceneStep = 0;
    D_800BCE60->f38C = 1;
    D_800BCE60->f38E = 1;
    D_800BCE60->f390 = 1;
    D_800BCE60->f392 = 1;
    D_800BCE60->difficulty = 1;

    D_800BCE60->f398 = 0xD0;
    D_800BCE60->f399 = 0xD0;
    D_800BCE60->f39A = 0;
    D_800BCE60->f39C = 1;
    D_800BCE60->f39D = 0;
    D_800BCE60->f39E = 0;
    D_800BCE60->f39F = 0;
    D_800BCE60->f3A0 = 0;
    D_800BCE60->f3A4 = 0;
    D_800BCE60->f3A5 = 0;
    D_800BCE60->f3A6 = 0;
    D_800BCE60->f3AE = 0;
    D_800BCE60->f3A7 = 1;
    D_800BCE60->f3A8 = 0;
    D_800BCE60->f3A9 = 1;
    D_800BCE60->f3AA = 1;
    D_800BCE60->f3AB = 1;

    D_800BCE60->f3AC = 0;
    D_800BCE60->f3B0 = 0;
    D_800BCE60->f3B4 = 0;
    D_800BCE60->f954 = 0;
    D_800BCE60->f95C.f2 = 0;

    D_800BCE60->f95C.f10 = 0;
    D_800BCE60->stageIndex = 0;
    D_800BCE60->input.flags = 0;
    D_800BCE60->input.repeat = 0;

    state = D_800BCE60;
    state->input.f3B = 0;
    state->input.holdB = 0;
    state->input.holdA = 0;
    D_800BCE60->f1048[0] = 0;
    D_800BCE60->f1048[9] = 0;
    D_800BCE60->afterDrawSync = 0;
    D_800BCE60->beforeDrawSync = 0;
    D_800BCE60->f1048[8] = 0;
    D_800BCE60->f1048[7] = 0;
    D_800BCE60->f1048[6] = 0;
    D_800BCE60->f1048[5] = 0;
    D_800BCE60->f1048[4] = 0;
    D_800BCE60->f1048[3] = 0;
    D_800BCE60->f1048[2] = 0;
    D_800BCE60->f1048[1] = 0;
    D_800BCE60->f1048[11] = 0;
    D_800BCE60->f1048[10] = 0;
    D_800BCE50->f70 = 1;
    D_800BCE50->f74 = 0;
    resetResidentArena(D_800BCE60->heapStart);
}

typedef struct { u8 bytes[8]; } StartupBytes;
extern u8 D_800BCB7C[];
Unk800BCB84_C8 D_800BCB74[2];

int func_800A2D28(int mode);
void func_8002654C(PadSample *input, Unk800BCB84_C8 *map, int count, int mode);
int PadInitDirect(u8 *, u8 *);
void PadStartCom(void);
int PadEnableCom(int);

void func_80025B00(void)
{
    StartupBytes initial;

    /* FAKE(dead): The original copies this block even though it never reads the local. */
    initial = *(StartupBytes *)D_800BCB7C;
    ResetCallback();
    func_800A2D28(0);
    while (!CdInit())
        ;
    CdSetDebug(0);
    VSync(3);
    ResetGraph(0);
    SetDispMask(1);
    InitGeom();
    SsUtReverbOff();
    InitCARD(0);
    StartCARD();
    _bu_init();
    func_8002654C(D_800BCE60->padInput, D_800BCB74, 2, 3);
    ExitCriticalSection();
}

void applyDisplayRequests(void)
{
    Unk800BCE48 *p = D_800BCE48;
    GameDisplay *d;
    GameFrame *q;
    u8 r, g, b;

    if (!p->f0)
        return;
    d = &gameDisplay;
    q = gameFrames;
    if (p->f0 & 0x40) {
        p->f0 &= ~0x40;
        switch (p->f4) {
        case 0:
            q[0].display = &d->display[0];
            q[1].display = &d->display[1];
            break;
        case 1:
            q[1].display = q[0].display = &d->display[2];
            break;
        }
    }
    if (p->f0 & 1) {
        p->f0 = (p->f0 & ~1) | 0x40;
        switch (p->f4) {
        case 0:
            q[0].draw = &d->draw[0];
            q[1].draw = &d->draw[1];
            break;
        case 1:
            q[1].draw = q[0].draw = &d->draw[2];
            break;
        }
    }
    if (p->f0 & 0x10) {
        p->f0 &= ~0x10;
        q[1].display = q[0].display = &p->movieDisplay;
        p->f0 |= 1;
    }
    if (p->f0 & 0x20) {
        p->f0 &= ~0x20;
        q[1].draw = q[0].draw = &p->movieDraw;
        p->f0 |= 1;
    }
    if (p->f0 & 2) {
        p->f0 &= ~2;
        d->display[0].screen.x = p->screenX;
        d->display[0].screen.y = p->screenY;
        d->display[1].screen.x = p->screenX;
        d->display[1].screen.y = p->screenY;
        d->display[2].screen.x = p->screenX;
        d->display[2].screen.y = p->screenY;
    }
    if (p->f0 & 4) {
        p->f0 &= ~4;
        d->draw[0].isbg = d->draw[1].isbg = d->draw[2].isbg = 0;
    }
    if (p->f0 & 8) {
        p->f0 &= ~8;
        r = p->f10;
        g = p->f11;
        b = p->f12;
        d->draw[0].isbg = d->draw[1].isbg = d->draw[2].isbg = 1;
        d->draw[0].r0 = r;
        d->draw[0].g0 = g;
        d->draw[0].b0 = b;
        d->draw[1].r0 = r;
        d->draw[1].g0 = g;
        d->draw[1].b0 = b;
        d->draw[2].r0 = r;
        d->draw[2].g0 = g;
        d->draw[2].b0 = b;
    }
}

void func_80025DDC(void)
{
    SetGeomOffset(0, 0);
    func_800A7138(0x115);
    D_800BCE48->f0 = 11;
    applyDisplayRequests();
    SetRCnt(0xF2000001, 0x1E00, 0x2000);
    StartRCnt(0xF2000001);
}

void func_80025E38(void)
{
    SpuCommonAttr attr;
    CdlATV mix;

    attr.mask = 0x3C3;
    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.cd.volume.left = 0x7FFF;
    attr.cd.volume.right = 0x7FFF;
    attr.cd.reverb = 1;
    attr.cd.mix = 1;
    SpuSetCommonAttr(&attr);

    mix.val0 = 0xFF;
    mix.val1 = 0;
    mix.val2 = 0xFF;
    mix.val3 = 0;
    CdMix(&mix);
}

void func_80025EA0(void)
{
    int *a;
    int b;

    b = peekResidentArena(streamReadSize(0));
    enqueueStreamRead(0, (void *)b, 0);
    syncStreamQueue(0);
    a = (int *)relocateOffsetList((void *)b);
    loadSampleBank((void *)a[4]);
    uploadTimList(relocateOffsetList((void *)a[0]), *(s32 *)a[0]);
    uploadTim((void *)a[1]);
    uploadTim((void *)a[2]);
    uploadTimList(relocateOffsetList((void *)a[3]), *(s32 *)a[3]);
    DrawSync(0);
    initTextQueue();
}

void func_80025F68(void)
{
    func_800257E8();
    resetPadProfiles(D_800BCE60->profiles);
    *(int *)((char *)D_800BCE60 + 0x120) |= 1;
    func_80025B00();
    func_80025DDC();
    func_80025E38();
    initStreamQueue();
    func_80025EA0();
    func_8002D75C();
    func_8002CBCC();
    func_8002D880(1);
}

void func_80025FE8(void)
{
    DrawSync(0);
    VSyncCallback(0);
    CdFlush();
    func_80027064();
    StopCARD();
    ResetGraph(3);
    StopCallback();
    printf(D_80010000);
}

s32 func_80026044(void)
{
    return 0x60000004;
}

void beginGameFrame(void)
{
    int *s = (int *)D_800BCE60;
    int x = s[1] ^ 1;
    GameFrame *p = &gameFrames[x];
    int *q;

    s[1] = x;
    q = (int *)p->ot;
    s[3] = (int)q;
    s[2] = (int)&p->ot[1];
    s[4] = (int)&p->ot[2];
    s[5] = (int)p->packets;
    ClearOTagR((u_long *)q, 3);
}

void presentGameFrame(void)
{
    GameFrame *frame;
    int f0;
    Unk800BCE60 *p;

    frame = &gameFrames[D_800BCE60->f4];
    PutDispEnv(frame->display);
    PutDrawEnv(frame->draw);
    if (~D_800BCE60->f0 & 4) {
        DrawOTag(&frame->ot[2]);
    }
    p = D_800BCE60;
    f0 = p->f0;
    if (~f0 & 0x20000000) {
        if (~f0 & 0x2000000) {
            p->frameCounter = p->frameCounter + 1;
        } else {
            p->f0 = f0 & 0xFDFFFFFF;
        }
        p = D_800BCE60;
    }
    p->f24 = p->f24 + 1;
}

void pollGamePads(void);
void updateGameVoices(void);
int dispatchSceneStep(void);
u32 *emitTextSprites(u32 *, u32 *);

int main(void)
{
    int *flags;
    int v;

    func_80025F68();
    VSync(0);
    SetDispMask(1);
    for (;;) {
        applyDisplayRequests();
        beginGameFrame();
        pollGamePads();
        mapPadInput(D_800BCE60->padInput, &D_800BCE60->input, D_800BCE60->profiles);
        updateGameVoices();
        dispatchSceneStep();
        pumpStreamQueue();
        D_800BCE60->f14 = (u_long *)emitTextSprites((u32 *)D_800BCE60->fC, (u32 *)D_800BCE60->f14);
        D_800BCE60->beforeDrawSync = GetRCnt(0xF2000001);
        DrawSync(0);
        D_800BCE60->afterDrawSync = GetRCnt(0xF2000001);
        VSync(D_800BCE48->f14);
        D_800BCE60->f20 = VSync(-1);
        ResetRCnt(0xF2000001);
        presentGameFrame();
        if (D_800BCE60->f0 & 8) {
            D_800BCE60->f0 &= ~8;
            DrawSync(0);
        }
        flags = &D_800BCE60->f0;
        v = *flags;
        if (v & 0x10000000) {
            *flags = v & 0xD3FFFFFF;
            continue;
        }
        if (v & 0x4000000) {
            *flags = (v & 0xFBFFFFFF) | 0x20000000;
        }
        flags = &D_800BCE60->f0;
        v = *flags;
        if (v & 0x8000000) {
            *flags &= 0xF7FFFFFF;
            *flags &= 0xDFFFFFFF;
        }
    }
}

extern int (*overlayLoadSteps[])(int, int);

int dispatchSceneStep(void)
{
    int result;

    if (D_800BCE60->overlay == D_800BCE60->loadedOverlay) {
        result = gameScenes[D_800BCE60->sceneIndex].steps[D_800BCE60->sceneStep]();
    } else {
        result = overlayLoadSteps[D_800BCE60->sceneStep](D_800BCE60->overlay, D_800BCE60->loadAddress);
        if (result & 0x02000000) {
            D_800BCE60->sceneStep = 0;
            D_800BCE60->loadedOverlay = D_800BCE60->overlay;
        }
    }
    if (result != 0) {
        if (result & 0x20000000) {
            D_800BCE60->sceneIndex = result & 0xFF;
            D_800BCE60->sceneStep = 0;
        } else if (result & 0x08000000) {
            D_800BCE60->sceneStep = 0;
            D_800BCE60->sceneIndex++;
        } else if (result & 0x10000000) {
            D_800BCE60->sceneStep = result & 0xFF;
        } else if (result & 0x04000000) {
            D_800BCE60->sceneStep++;
        }
        if (result & 0x28000000) {
            D_800BCE60->overlay = gameScenes[D_800BCE60->sceneIndex].overlay;
            D_800BCE60->loadAddress = gameScenes[D_800BCE60->sceneIndex].loadAddress;
            D_800BCE60->heapStart = gameScenes[D_800BCE60->sceneIndex].heapStart;
            if (D_800BCE60->overlay < 0) {
                D_800BCE60->loadedOverlay = -1;
            }
        }
        if (result & 0x40000000) {
            resetResidentArena(D_800BCE60->heapStart);
            D_800BCE60->f0 |= 8;
        }
    }
    return 0;
}

void func_8002654C(PadSample *input, Unk800BCB84_C8 *map, int count, int mode)
{
    int i;
    u8 *bytes = (u8 *)D_800BCB84;
    for (i = 0; i < sizeof(Unk800BCB84); i++)
        *bytes++ = 0;
    D_800BCB84->fC8 = map;
    D_800BCB84->fC4 = count;
    D_800BCB84->mode = mode;
    for (i = 0; i < 8; i++) {
        GamePadSlot *p = &D_800BCB84->slots[i];
        s16 id;
        id = i < 4 ? 0 : 12;
        id += i;
        p->id = id;
        p->input = input;
        input++;
    }
    PadInitDirect(D_800BCB84->raw[0], D_800BCB84->raw[1]);
    PadStartCom();
    PadEnableCom(3);
}

int func_800265F0(short *a0, short *a1)
{
    while (*a0 == *a1)
    {
        if (*(unsigned short *)a0 == 0)
            return 0;
        a0++;
        a1++;
    }
    return *a0 - *a1;
}

int func_80026628(short *modes)
{
    unsigned i;
    PadModeRecord *p;

    i = 0;
    p = padModeRecords;
    for (;;)
    {
        if (func_800265F0(modes, p->modes) == 0)
            return p->device;
        i = i + 1;
        if (i < 2)
        {
            p++;
            continue;
        }
        return -2;
    }
}
