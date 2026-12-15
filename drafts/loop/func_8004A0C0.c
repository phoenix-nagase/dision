/* claude-sonnet-5-5, round 3 of 6: size differs: retail 536, built 524 (79 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern short D_800104AC[];

void func_8004A0C0(int a)
{
    unsigned char *s1;
    int *s0;
    int d, ang, x, y, dx, dy;
    unsigned cur;
    short sd;

    s1 = (unsigned char *)D_800BCEC0 + a * 184;
    s0 = (int *)D_800BCE5C[a];
    switch (s1[0x64]) {
    case 0:
        s1[0x64] = 1;
        s0[0x38 / 4] = 0;
        s0[0x3C / 4] = 0;
        s0[0x40 / 4] = 0;
        s0[0x20 / 4] = 0;
        s0[0x24 / 4] = 0;
        s0[0x28 / 4] = 0;
        *(short *)(s1 + 0x80) = 0;
        *(short *)(s1 + 0x82) = 0;
        *(short *)(s1 + 0x84) = 0;
        break;
    case 1:
        ang = func_80030D54((*(int *)(s1 + 0x68) - s0[2]) >> 12,
                            (*(int *)(s1 + 0x70) - s0[4]) >> 12);
        cur = *(unsigned short *)((char *)s0 + 0x1A);
        d = (ang - cur) & 0x3FFF;
        if (d >= 0x2000)
            d |= 0xC000;
        sd = d;
        if (sd > 0x40)
            *(short *)((char *)s0 + 0x1A) = cur + 0x40;
        else if (sd < -0x40)
            *(short *)((char *)s0 + 0x1A) = cur - 0x40;
        else
            *(short *)((char *)s0 + 0x1A) = cur + sd;
        if (sd == 0)
            s1[0x64] = 2;
        break;
    case 2:
        x = D_800104AC[*(unsigned short *)((char *)s0 + 0x1A) & 0x3FFF];
        x = x * 5 >> 2;
        y = D_800104AC[(*(unsigned short *)((char *)s0 + 0x1A) & 0x3FFF) + 0x1000];
        s0[2] = s0[2] + x;
        s0[4] = s0[4] + (y * 5 >> 2);
        dx = (*(int *)(s1 + 0x68) - s0[2]) >> 12;
        dy = (*(int *)(s1 + 0x70) - s0[4]) >> 12;
        if (dx < 0) dx = -dx;
        if (dx < 5) {
            if (dy < 0) dy = -dy;
            if (dy < 5) {
                s0[2] = *(int *)(s1 + 0x68);
                s0[4] = *(int *)(s1 + 0x70);
                s1[0x64] = 3;
            }
        }
        break;
    case 3:
        s1[0x63] = 0xFF;
        break;
    default:
        s1[0x64] = 0;
        break;
    }
}
