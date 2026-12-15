/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 224, built 228 (54 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BD068;
extern int D_800BD06C;

void func_80061534(int *a)
{
    int x, y, xh, yh, n, i, r1, r2;
    short *p;

    x = a[0] + 0x8000 + D_800BD068;
    y = a[2] + 0x8000 + D_800BD06C;
    xh = x >> 11;
    x &= 0x7FF;
    yh = y >> 11;
    y &= 0x7FF;
    a[0xF] = yh + 0x80;
    a[0xE] = xh + 0x80;
    a[0x10] = x - 0x400;
    a[0x11] = y - 0x400;
    n = a[6];
    for (i = 0, p = (short *)a; i < n; i++, p += 2) {
        r1 = p[0xE] + x;
        if (r1 < -0x8000)
            r1 = -0x8000;
        else if (r1 > 0x77FF)
            r1 = 0x77FF;
        r2 = p[0xF] + y;
        if (r2 < -0x8000)
            r2 = -0x8000;
        else if (r2 > 0x77FF)
            r2 = 0x77FF;
        p[0xE] = r1;
        p[0xF] = r2;
    }
}
