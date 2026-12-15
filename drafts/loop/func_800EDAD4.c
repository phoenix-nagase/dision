/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"

extern void *D_80112DB0;
extern void func_800EC6B4(void *, void *, void *, void *, int);

void func_800EDAD4(void)
{
    u16 *p;
    u16 a[4];
    u16 b[4];
    u16 c[4];
    u16 d[4];
    int arg;

    p = *(u16 **)D_80112DB0;
    *(u16 **)D_80112DB0 = p + 0xA;

    a[0] = p[0];
    a[1] = p[1];
    a[2] = p[2];
    a[3] = p[3];

    b[0] = p[0];
    b[1] = p[1];
    b[2] = p[2];
    b[3] = p[3];

    c[0] = p[6];
    c[1] = p[7];
    c[2] = 0x100;
    c[3] = 1;

    d[0] = p[8];
    d[1] = p[9];
    d[2] = p[2];
    d[3] = p[3] * 2;

    arg = *(int *)((char *)p + 0xF34);

    func_800EC6B4(a, b, c, d, arg);
}
