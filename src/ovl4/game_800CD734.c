#include "common.h"
#include "ovl4/functions.h"

/* Used by this file alone; defined in another. */
extern int *D_800D1544;

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CD734);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CD780);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CDEFC);

void func_800CDF38(void)
{
    int *base;
    int *src;
    int *dst;
    unsigned i;

    base = D_800D1544;
    dst = base + 1;
    src = base + 0xC;
    for (i = 0; i < 0x108; i++)
    {
        *dst = *src;
        dst++;
        src++;
    }
    for (i = 0; i < 0xB; i++)
    {
        *dst = 0;
        dst++;
    }
}

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CDF88);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CDFDC);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CDFEC);

void func_800CE040(void)
{
    int pad;

    func_800CDFEC();
    func_800CE154(0x20);
    func_800CDFEC();
}

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CE070);
