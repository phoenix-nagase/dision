/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern int (*D_80194EB0)();
extern int _padSioRW2();

int func_80136148(u8 *p)
{
    int a1;
    int r;

    a1 = 0;
    if ((*(u8 *)(*(u32 *)(p + 0x3C)) >> 4) == 8)
        a1 = (*(u8 *)(p + 0x36) == 0);

    r = D_80194EB0(p, a1);
    r = _padSioRW2(p, r & 0xFF);

    if (r == 0x5A)
        return r;
    if (r == 0)
        return r;
    if (r >= 0)
        return -9;
    return r;
}
