/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 5 word(s) differ */
#include "common.h"

extern int (*D_80194EC0)();
extern int D_80194F28;
extern void _padSioRW();

void func_80135F68(int a0)
{
    int r;
    int v1;

    r = D_80194EC0(a0);
    v1 = *(int *)(a0 + 0x3C);
    D_80194F28 = r;
    *(char *)v1 = 0;
    _padSioRW(a0, -2);
}
