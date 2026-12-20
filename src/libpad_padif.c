#include "common.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padif", func_80135F68);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padif", func_80135FB0);

extern int D_80194F28;
extern void (* volatile D_80194EC0)(u8 *);
extern int D_80194EF4;
extern volatile int D_80194F20;
extern int _padSioRW2(u8 *, int);

int func_80136088(u8 *p)
{
    int r;
    int t;
    int a1;

    if (D_80194F28 != 0) {
        D_80194EC0(*(u8 **)(p + 0xC) + 0x1E0);
        D_80194EC0(*(u8 **)(p + 0xC) + 0x2D0);
    }

    a1 = 0;
    if (p[0x36] == 0)
        a1 = D_80194EF4;

    r = _padSioRW2(p, a1);
    if (r < 0)
        return r;

    if ((r & 0xF0) == 0)
        return -9;

    t = (r & 0xF) << 1;
    D_80194F20 = t;
    if (t == 0)
        D_80194F20 = 0x20;

    return 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padif", func_80136148);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padif", func_801361D4);
