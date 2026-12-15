/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 216, built 212 (40 word(s) differ word by word) */
#include "common.h"

extern int D_80194EE8;
extern int D_80194EF8;
extern int D_80194EE4;
extern void (*D_80194ED8)();
extern void (*D_80194ED4)();
extern int D_80194F28;
extern void (* volatile D_80194EC0)();
extern void _padSioRW2();

void func_80135FB0(volatile u8 *p)
{
    if (D_80194EE8 == D_80194EF8 && D_80194EE4 != 0) {
        D_80194ED8();
        D_80194ED4();
    }
    if (D_80194F28 != 0) {
        D_80194EC0(*(volatile u32 *)(p + 0xC));
        D_80194EC0(*(volatile u32 *)(p + 0xC) + 0xF0);
    }
    if (p[0x36] != 0)
        _padSioRW2((u8 *)p, p[0x36]);
    else
        _padSioRW2((u8 *)p, 0x42);
}
