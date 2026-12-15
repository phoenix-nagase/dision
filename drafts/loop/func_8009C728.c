/* claude-sonnet-5-5, round 1 of 2: size differs: retail 216, built 204 (41 word(s) differ word by word) */
#include "common.h"

extern int D_800B46C4;
extern int D_800B46D4;
extern int D_800B46C0;
extern void (*D_800B46B4)(void);
extern void (*D_800B46B0)(void);
extern int D_800B4704;
extern void (*D_800B469C)(int);
extern void _padSioRW2(void *, int);

void func_8009C728(unsigned char *p)
{
    if (D_800B46C4 == D_800B46D4 && D_800B46C0 != 0) {
        D_800B46B4();
        D_800B46B0();
    }
    if (D_800B4704 != 0) {
        D_800B469C(*(int *)(p + 0xC));
        D_800B469C(*(int *)(p + 0xC) + 0xF0);
    }
    _padSioRW2(p, p[0x37] ? p[0x37] : 0x42);
}
