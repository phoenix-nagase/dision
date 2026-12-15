#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80090210);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009044C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80090A74);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80090BF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80090ED0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800911B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80091370);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80091654);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800916A8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80091A70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80091CE8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80092014);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009211C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80092168);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009236C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80092850);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800928F4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80092AB8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80092B04);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80092B80);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80092D90);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093040);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009319C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093324);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093484);

void func_8009351C(void *src, int mode)
{
    struct {
        int f0, f4, f8, fC;
        char pad[6];
        short f16, f18, f1A;
    } *d;
    int t, u;
    int h;

    d = (void *)func_80092B04();
    if (d == 0) return;
    t = *(int *)((char *)src + 0xC);
    u = *(int *)((char *)src + 0x10);
    d->f4 = t;
    d->f8 = u;
    t = *(int *)((char *)src + 0x14);
    u = *(int *)((char *)src + 0x4);
    d->fC = t;
    d->f0 = u;
    h = *(short *)((char *)src + 0xA);
    d->f16 = 0;
    d->f1A = h;
    if (mode < 4) {
        t = (mode & 3) << 8;
    } else {
        t = ((mode & 1) + 1) << 8 | 0x10;
    }
    d->f18 = t;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800935AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800937D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093944);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800939D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093B2C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093BC4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093C90);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093D1C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80093FC0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009423C);

void func_80094380(int a0)
{
    if (a0 == 500)
    {
        func_8009423C(0);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800943A8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80094718);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800948A0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800949AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80094AC8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80094D10);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80094F50);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095018);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095074);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095298);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009546C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800957A4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095930);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095CB8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80095FA0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80096184);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800962B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800963F8);

void func_80096518(short *dst, short *s1, short *s2)
{
    dst[0] = (s1[0] + s2[0]) >> 1;
    dst[1] = (s1[1] + s2[1]) >> 1;
    dst[2] = (s1[2] + s2[2]) >> 1;
    {
        u32 a = *(u32 *)(s1 + 6);
        u32 b = *(u32 *)(s2 + 6);
        *(u32 *)(dst + 6) = (((a & 0xFF00FF) + (b & 0xFF00FF)) >> 1 & 0xFF00FF)
                          | (((a & 0xFF00FF00) + (b & 0xFF00FF00)) >> 1 & 0xFF00FF00);
    }
    {
        int a = *(u16 *)(s1 + 9);
        int b = *(u16 *)(s2 + 9);
        *(u16 *)(dst + 9) = (((a & 0xFF00FF) + (b & 0xFF00FF)) >> 1 & 0xFF00FF)
                          | (((a & (int)0xFF00FF00) + (b & (int)0xFF00FF00)) >> 1 & 0xFF00);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800965D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80096630);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80096A48);

void func_8009754C(int a0, int a1)
{
    int t;
    t = func_80096A48(a0);
    func_800962B8(a1, t);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009757C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_800976F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80097EB4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098044);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009830C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098414);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098714);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098850);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098C68);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80098DBC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80099428);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80099750);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_80099894);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009A484);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009A5D0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009A800);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009A944);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009B4EC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009B6AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009B6B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80090210", func_8009B7CC);

void func_8009B904(void)
{
    D_800BCE60->f44 = 0;
}
