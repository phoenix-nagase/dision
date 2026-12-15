/* deepseek/deepseek-v4.1-flash-1214, round 5 of 7: 28 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_800807A4(int *, int *, int);

void func_8007FCA0(int mode, int *p)
{
    int a[3];
    int b[3];
    int x, y, z;
    int xh, zh, yh;
    int bx, by, bz;
    int shift;
    int mask;
    int byte;

    x = p[1] << 12;
    y = p[2] << 12;
    z = p[3] << 12;
    a[0] = x;
    a[1] = y;
    a[2] = z;

    xh = p[1] >> 20;
    zh = p[3] >> 20;
    yh = p[2] >> 20;
    bx = xh << 12;
    bz = zh << 12;
    b[0] = bx;
    b[2] = bz;
    by = yh << 12;
    b[1] = by;

    switch (mode) {
    case 0:
        func_800807A4(a, b, (((unsigned int *)p)[4] & 0xFFF) | (((((unsigned int *)p)[4] >> 12) & 0xFFF) << 16));
        break;
    case 1:
        {
            unsigned int w;
            w = ((unsigned int *)p)[4];
            byte = ((u8 *)p)[2];
            shift = w & 0xFFF;
            mask = (w >> 12) & 0xFFF;
            if (shift != 0) {
                b[0] = bx << shift;
                b[1] = by << shift;
                b[2] = bz << shift;
            }
            b[0] += x;
            b[2] += z;
            b[1] += y;
            func_80083054(a, b, mask, byte);
        }
        break;
    }
}
