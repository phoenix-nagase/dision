#include "common.h"
#include "ovl4/functions.h"
#include "ovl4/variables.h"

/* Used by this file alone; defined in another. */
extern char D_800BCE60[];
extern char D_800D1504[];

void func_800CE0C0(int arg)
{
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
        D_800D1544->f452 = 1;
        break;
    case 2:
        D_800D1544->f452 = 2;
        break;
    }
}

extern s32 func_8002DBE0(s32);

void func_800CE154(int arg)
{
    u8 column;
    Ovl4Text *p;
    int row;

    if (arg < 0x20) {
        func_800CE0C0(arg);
        if (arg != 0)
            func_8002DBE0(0x3F);
    } else {
        p = D_800D1544;
        row = p->row;
        p->text.cells[row * 44 + p->column] = arg;
        column = D_800D1544->column + 1;
        D_800D1544->column = column;
        if (column >= 44)
            func_800CDF88();
        D_800D1544->f453 = 0;
        func_8002DBE0(0x3F);
    }
}

void func_800CE218(u8 *s)
{
    int c;
    u8 column;

    c = *s++;
    if (c != 0) {
        do {
            if (c < 0x20) {
                func_800CE0C0(c);
            } else {
                D_800D1544->text.cells[D_800D1544->row * 44 + D_800D1544->column] = c;
                column = D_800D1544->column + 1;
                D_800D1544->column = column;
                if (column >= 44)
                    func_800CDF88();
            }
            c = *s++;
        } while (c != 0);
    }
}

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
