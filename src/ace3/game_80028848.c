#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libcd.h"
#include "psyq/libpress.h"

/* Used by this file alone; defined in another. */
Unk800BCBA4 *D_800BCBA4;
Unk800BCBA8 *D_800BCBA8;
extern char D_80010380[];
extern char D_800B01E0[];
extern char D_800B0220[];
extern char D_800B0260[];
extern char D_800B02A0[];
extern char D_800B02E0[];
extern char D_800B02F8[];
extern char D_800B0310[];
extern char D_800B0328[];

void func_80028848(int a0, void *a1)
{
    u8 *p = a1;
    *(int *)(p + 0x58) = 0;
    switch (a0 - 1) {
    case 0:
        func_800287BC((short *)p, (short *)D_800B01E0);
        *(short *)(p + 0x50) = 0;
        *(int *)(p + 0x58) |= 0x18;
        break;
    case 1:
        func_800287BC((short *)p, (short *)D_800B0220);
        func_800287E4((Unk800287E4 *)(p + 0x40), (Unk800287E4 *)D_800B02E0);
        *(int *)(p + 0x58) |= 0x18;
        break;
    case 3:
        func_800287BC((short *)p, (short *)D_800B0220);
        func_800287E4((Unk800287E4 *)(p + 0x40), (Unk800287E4 *)D_800B02F8);
        *(int *)(p + 0x58) |= 0x18;
        break;
    case 7:
        func_800287BC((short *)p, (short *)D_800B0260);
        func_800287E4((Unk800287E4 *)(p + 0x40), (Unk800287E4 *)D_800B0310);
        *(int *)(p + 0x58) |= 0x18;
        break;
    case 15:
        func_800287BC((short *)p, (short *)D_800B02A0);
        func_800287E4((Unk800287E4 *)(p + 0x40), (Unk800287E4 *)D_800B0328);
        *(int *)(p + 0x58) |= 0x18;
        break;
    default:
        func_800287BC((short *)p, (short *)D_800B01E0);
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_8002895C);

int func_80028A7C(int a0)
{
    short y;

    a0 = a0 + rsin(((short)a0 / 2) & 0xFFF) * 7 / 24;
    y = a0;
    if ((short)a0 < -0x1000) {
        y = -0x1000;
    }
    if (y >= 0x1000) {
        y = 0xFFF;
    }
    return y;
}

int func_80028B1C(int x)
{
    int t;
    short r;

    t = x + rsin(-((short)x / 2) & 0xFFF) * 7 / 24;
    r = t;
    if (r < -0x1000) {
        r = -0x1000;
    }
    if (r >= 0x1000) {
        r = 0xFFF;
    }
    return r;
}

void func_80028BC0(void *arg0)
{
    void *s0;

    s0 = arg0;
    func_8002937C();
    if (s0 != 0)
    {
        func_80028848(1, s0);
        func_80028848(2, s0 + 0x5C);
        func_80028848(4, s0 + 0xB8);
        func_80028848(8, s0 + 0x114);
        func_80028848(0x10, s0 + 0x170);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80028C24);

void func_8002937C(void)
{
    s32 i;
    Unk800BCBA4 *p = D_800BCBA4;

    for (i = 5; i >= 0; i--, p++)
        p->f0 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_8002939C);

void func_800293F0(int arg)
{
    if (arg < 0x20)
        return;
    {
        char *p = func_8002939C(5);
        if (p == 0)
            return;
        p[0] = 1;
        arg = arg >> 5;
        if (arg >= 0x6D)
            arg = 0x69;
        p[2] = arg;
    }
}

void func_80029448(int arg)
{
    char *p;

    if ((*(int *)((char *)D_800BCE60 + 0x120) & 3) == 3 && arg != 7 && arg != 0xB)
    {
        p = func_8002939C(9);
        if (p != 0)
        {
            p[2] = 0xFF;
            if (arg == 6 || arg == 0xA)
                p[0] = 2;
            else
                p[0] = 1;
        }
    }
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80028848", D_80010380);

void func_800294C4(int arg)
{
    char *p;
    S12 buf;
    u8 *t;

    if ((*(int *)((char *)D_800BCE60 + 0x120) & 3) != 3)
        return;
    p = func_8002939C(3);
    if (p == 0)
        return;
    buf = *(S12 *)D_80010380;
    arg = arg - 1;
    if ((unsigned)arg >= 6) {
        *p = 0;
        return;
    }
    t = &buf.d[arg * 2];
    p[2] = t[0];
    p[0] = t[1];
    if (arg == 2)
        return;
    p[1] = 1;
}

void func_80029588(void)
{
    char *s;

    s = func_8002939C(0x10);
    if (s != 0) {
        s[0] = 10;
        s[2] = (rand() & 0x3F) + 0xA8U;
    }
}

void func_800295CC(void)
{
    char *p;

    p = func_8002939C(0x14);
    if (p != 0) {
        p[0] = 3;
        p[2] = 0xE6;
    }
}

void func_80029604(void)
{
    char *p = (char *)func_8002939C(30);

    if (p != 0) {
        p[0] = 15;
        p[2] = 0xFA;
    }
}

void func_8002963C(void)
{
    char *p = func_8002939C(0xFA);

    if (p != 0)
    {
        p[0] = 0x3C;
        p[2] = 0xFF;
    }
}

void func_80029674(void) {
    char *p = func_8002939C(0xA0);
    if (p) {
        p[0] = 1;
        p[2] = (rand() & 0x3F) + 0x41;
    }
}

void func_800296B8(void)
{
    unsigned char *p = func_8002939C(0xB4);
    if (p) {
        p[0] = 9;
        p[2] = 0xFF;
    }
}

void func_800296F0(void)
{
    char *s;

    s = func_8002939C(0xA1);
    if (s != 0) {
        s[0] = 1;
        s[2] = (rand() & 0x3F) + 0x61;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029734);

int func_8002995C(s32 arg0)
{
    s32 i = arg0 & 0x7FF;

    if (arg0 & 0x800)
        return D_800BCBA8->f1C + i * 8;
    else
        return D_800BCBA8->f18 + i * 8;
}

void func_8002999C(int a0)
{
    int s[8];
    int pad[2]; /* FAKE(pad): frame size, 8 bytes no code touches */

    s[0] = 0x200;
    if (a0)
        s[6] = 0;
    else
        s[6] = 1;
    SpuSetCommonAttr((SpuCommonAttr *)s);
}

void func_800299D8(int vol, int flag)
{
    char buf[4];

    if (vol >= 0x97)
        vol = 0x96;
    else if (vol < 0)
        vol = 0;

    if (flag)
    {
        vol = vol >> 1;
        buf[3] = vol;
        buf[2] = vol;
        buf[1] = vol;
        buf[0] = vol;
    }
    else
    {
        buf[2] = vol;
        buf[0] = vol;
        buf[3] = 0;
        buf[1] = 0;
    }

    CdMix((CdlATV *)buf);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029A44);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029BD8);

Unk800BCBAC *D_800BCBAC;
int D_800BCE80;

void func_80029D70(int a0, int *a1)
{
    int v;

    D_800BCBA8->f28 = a1[0];
    D_800BCBA8->f2C = a1[1];
    v = a0 & 0xFF;
    if (v == 1) {
        if (D_800BCBA8->f24 != 0) {
            if (DecDCToutSync(1) != 0) {
                D_800BCE80 = v;
                return;
            }
        }
        func_80029BD8();
    } else {
        D_800BCBAC->f34 = 5;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029DFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029E74);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80028848", func_80029FE4);

void func_8002A200(unsigned char a0, int *a1)
{
    Unk800BCBAC *p;
    void (*fn)(int *);

    D_800BCBA8->f28 = a1[0];
    D_800BCBA8->f2C = a1[1];

    if (a0 == 5)
    {
        p = D_800BCBAC;
        if (~p->f0 & 0x80)
        {
            p->f20 = 0xFF;
            p->f34 = 1;
            p->f0 = (p->f0 | 0x20) & ~0x10;
            if (p->f24)
            {
                p->f10 = p->f24 + 1;
                p->f24 = 0;
            }
        }
        else
        {
            return;
        }
    }
    else if (a0 != 2)
    {
        return;
    }

    fn = D_800BCBAC->fC;
    if (fn)
        fn(a1);
}
