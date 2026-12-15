/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 256, built 260 (61 word(s) differ word by word) */
#include "common.h"

extern int *D_800BCEB0;
extern int D_800BCE54;

void func_80084E6C(int *a, int *b)
{
    int *p, *q;
    int x, y, s, c, d, e, f;

    x = a[1];
    y = b[1];
    s = ((x - D_800BCEB0[1]) >> 12) + (y >> 10);
    if (s < 0)
        return;
    if (s < (rand() & 0xFFF))
        return;
    p = (int *)0x1F800000;
    q = (int *)0x1F800010;
    c = a[0];
    d = a[2];
    e = b[0];
    f = b[2];
    p[1] = x + y;
    q[1] = y;
    p[0] = c + e * 2;
    p[2] = d + f * 2;
    q[0] = e;
    q[2] = f;
    if (D_800BCE54 & 2)
        func_800829BC(q, 8);
    else
        func_800827E0(q, 8);
}
