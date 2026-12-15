/* claude-opus-5-5, round 2 of 2: size differs: retail 172, built 168 (32 word(s) differ word by word) */
#include "common.h"

extern int D_800B4704;
extern void (*D_800B469C)(int);
extern int D_800B46D0;
extern int D_800B46FC;
extern int _padSioRW2(void *, int);

int func_8009C800(int *p)
{
    int r;
    int a;

    if (*(volatile int *)&D_800B4704) {
        a = p[3] + 0x1E0;
        (*(void (* volatile *)(int))&D_800B469C)(a);
        a = p[3] + 0x2D0;
        (*(void (* volatile *)(int))&D_800B469C)(a);
    }
    a = 0;
    if (((unsigned char *)p)[0x37] == 0)
        a = *(volatile int *)&D_800B46D0;
    r = _padSioRW2(p, a);
    if (r >= 0) {
        r = (r & 0xF) << 1;
        *(volatile int *)&D_800B46FC = r;
        if (r == 0) {
            *(volatile int *)&D_800B46FC = 0x20;
        }
        r = 0;
    }
    return r;
}
