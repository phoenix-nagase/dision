/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 216, built 212 (41 word(s) differ word by word) */
#include "common.h"

extern int D_800B46C4;
extern int D_800B46D4;
extern int D_800B46C0;
extern void (*D_800B46B4)();
extern void (*D_800B46B0)();
extern int D_800B4704;
extern void (* volatile D_800B469C)();
extern void _padSioRW2();

void func_8009C728(u8 *p)
{
    if (D_800B46C4 == D_800B46D4 && D_800B46C0 != 0) {
        D_800B46B4();
        D_800B46B0();
    }

    if (D_800B4704 != 0) {
        D_800B469C(*(int *)(p + 0xC));
        D_800B469C(*(int *)(p + 0xC) + 0xF0);
    }

    if (p[0x37] == 0)
        _padSioRW2(p, 0x42);
    else
        _padSioRW2(p, p[0x37]);
}
