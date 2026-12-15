#include "common.h"
#include "ovl4/functions.h"

/* Used by this file alone; defined in another. */
extern char D_800BCE60[];
extern int *D_800D1544;
extern char D_800D1504[];

void func_800CE0C0(int arg)
{
    char *p;

    switch (arg) {
    case 13:
        func_800CDFDC();
        break;
    case 10:
        func_800CDF88();
        break;
    case 8:
        func_800CE040();
        break;
    case 1:
        p = (char *)D_800D1544;
        p[0x452] = 1;
        break;
    case 2:
        p = (char *)D_800D1544;
        p[0x452] = 2;
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CE154);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CE218);

INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", D_800CD690);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CE2E4);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CE498);

INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", D_800CD6D4);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CE554);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CE808);

int func_800CE9B4(void)
{
    int v;

    v = *(int *)(*(int *)D_800BCE60 + 4);
    return func_800A8500((int)D_800D1504 + (v << 3), 0x2C0, 0);
}

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CE9F4);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CED74);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CE0C0", func_800CEEFC);
