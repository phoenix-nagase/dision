#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

/* Used by this file alone; defined in another. */
extern char D_80010000[];
extern int D_800B01C4[];
typedef struct {
    DRAWENV *draw;
    DISPENV *display;
    u_long ot[3];
    u_long packets[1024];
} GameFrame;

typedef struct {
    DRAWENV draw[3];
    DISPENV display[3];
    Unk800BCE48 control;
    u8 pad168[0x70];
    GameFrame frames[2];
    Unk800BCE60 state;
    u8 pad3238[0x94];
    Unk800BCE50 scene;
    u8 pad3330[0x18];
} GameDisplay;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(GameFrame) == 0x1014, "frame stride");
_Static_assert(__builtin_offsetof(GameDisplay, control) == 0x150, "control");
_Static_assert(__builtin_offsetof(GameDisplay, frames) == 0x1D8, "frames");
_Static_assert(__builtin_offsetof(GameDisplay, state) == 0x2200, "state");
_Static_assert(__builtin_offsetof(GameDisplay, scene) == 0x32CC, "scene");
_Static_assert(sizeof(GameDisplay) == 0x3348, "display extent");
#endif

static GameDisplay gameDisplay;
GameFrame *gameFrames;

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800257E8", D_80010000);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_800257E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025B00);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025BC8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025DDC);

void func_80025E38(void)
{
    struct {
        u32 mask;
        short a, b;
        int pad1[2];
        short c, d;
        u32 e, f;
        int pad2[3];
    } attr;
    unsigned char mix[4];

    attr.mask = 0x3C3;
    attr.a = 0x3FFF;
    attr.b = 0x3FFF;
    attr.c = 0x7FFF;
    attr.d = 0x7FFF;
    attr.e = 1;
    attr.f = 1;
    SpuSetCommonAttr((SpuCommonAttr *)&attr);

    mix[0] = 0xFF;
    mix[1] = 0;
    mix[2] = 0xFF;
    mix[3] = 0;
    CdMix((CdlATV *)mix);
}

void func_80025EA0(void)
{
    int *a;
    int b;

    b = func_80027478(func_8002C5E0(0));
    func_8002C7AC(0, (s32 **)b, 0);
    func_8002C580(0);
    a = (int *)relocateOffsetList((void *)b);
    func_8002D96C(a[4]);
    func_8002722C(relocateOffsetList((void *)a[0]), *(s32 *)a[0]);
    uploadTim((void *)a[1]);
    uploadTim((void *)a[2]);
    func_8002722C(relocateOffsetList((void *)a[3]), *(s32 *)a[3]);
    DrawSync(0);
    initTextQueue();
}

void func_80025F68(void)
{
    func_800257E8();
    func_80028BC0((char *)D_800BCE60 + 0x15C);
    *(int *)((char *)D_800BCE60 + 0x120) |= 1;
    func_80025B00();
    func_80025DDC();
    func_80025E38();
    func_8002BCD8();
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

typedef struct {
    int f0;
    int f4;
    char pad[0x1C];
    int f24;
    int f28;
} FrameCounters;

void presentGameFrame(void)
{
    GameFrame *frame;
    int f0;
    FrameCounters *p;

    frame = &gameFrames[((FrameCounters *)D_800BCE60)->f4];
    PutDispEnv(frame->display);
    PutDrawEnv(frame->draw);
    if (~((FrameCounters *)D_800BCE60)->f0 & 4) {
        DrawOTag(&frame->ot[2]);
    }
    p = (FrameCounters *)D_800BCE60;
    f0 = p->f0;
    if (~f0 & 0x20000000) {
        if (~f0 & 0x2000000) {
            p->f28 = p->f28 + 1;
        } else {
            p->f0 = f0 & 0xFDFFFFFF;
        }
        p = (FrameCounters *)D_800BCE60;
    }
    p->f24 = p->f24 + 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", main);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80026350);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_8002654C);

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

int func_80026628(int a0)
{
    unsigned i;
    int *p;

    i = 0;
    p = D_800B01C4;
    for (;;)
    {
        if (func_800265F0((short *)a0, (short *)p[1]) == 0)
            return p[0];
        i = i + 1;
        if (i < 2)
        {
            p += 2;
            continue;
        }
        return -2;
    }
}
