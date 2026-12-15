/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 96, built 92 (24 word(s) differ word by word) */
#include "common.h"

extern int func_8002877C(void *, void *, void *);
extern void func_800F4928(short, short, void *);
extern char *D_80112E00;

void func_800F4AE0(void *a0, void *a1, void *a2, void *a3)
{
    char buf[0x200];
    int t;
    char *p;

    (void)&a0;
    (void)&a1;
    (void)&a2;
    (void)&a3;

    t = func_8002877C(buf, a0, &t);
    p = D_80112E00 + 0x8000;
    func_800F4928(*(short *)(p + 0x28E4), *(short *)(p + 0x28E6), buf);
    *(int *)(p + 0x28D0) = t;
}
