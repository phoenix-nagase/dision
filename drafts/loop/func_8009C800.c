/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 172, built 168 (32 word(s) differ word by word) */
#include "common.h"

extern int D_800B4704;
extern void (*D_800B469C)();
extern int D_800B46D0;
extern volatile int D_800B46FC;
extern int _padSioRW2();

int func_8009C800(char *p)
{
    int r;
    int a1;

    if (D_800B4704) {
        D_800B469C(*(int *)(p + 0xC) + 0x1E0);
        D_800B469C(*(int *)(p + 0xC) + 0x2D0);
    }

    a1 = 0;
    if (*(unsigned char *)(p + 0x37) == 0)
        a1 = D_800B46D0;

    r = _padSioRW2(p, a1);
    if (r < 0)
        return r;

    r = (r & 0xF) << 1;
    D_800B46FC = r;

    if (r == 0) {
        D_800B46FC = 0x20;
        return 0;
    }
    return 0;
}
