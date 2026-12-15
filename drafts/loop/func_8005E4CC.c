/* claude-sonnet-5-5, round 3 of 6: size differs: retail 528, built 512 (132 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int *func_8005E4CC(short *tab, int *p, int *out)
{
    int a = 0, c = 0, y = 0, x, first;
    int s4 = p[0x40/4] - 0x400, s6 = p[0x44/4] - 0x400;
    int t9 = p[0x4C/4];
    int fp = p[1];
    int o8 = p[0x38/4], o0 = p[0x3C/4];
    int *row = p;
    short *o = (short *)out;
    short *q;
    while (y < p[0x5C/4]) {
        int t4 = p[0x48/4];
        int t6 = (t9 << 11) - s6;
        int u = o0 + t9;
        int um = u & 7;
        first = -1;
        x = 0;
        q = o + 4;
        while (x < p[0x58/4]) {
            int bit = 1 << x;
            if (row[0x60/4] & bit) {
                int v = o8 + t4;
                int w = v;
                int uu = u;
                int tv;
                if ((short)v < 0)
                    w = v & 7;
                if ((short)u < 0)
                    uu = um;
                if ((short)w >= 0x100)
                    w = (w & 7) | 0xF8;
                if ((short)uu >= 0x100)
                    uu = (uu & 7) | 0xF8;
                tv = tab[((short)uu << 8) + (short)w];
                if (tv & 0x1FF) {
                    tv |= x << 16;
                    c |= bit;
                    if (first < 0) {
                        first = x;
                        tv |= 0x400000;
                    } else if (((a >> (x - 1)) & 3) == 3)
                        tv |= 0xE000000;
                    else
                        tv |= 0x8000000;
                    o[0] = (t4 << 11) - s4;
                    q[-3] = -fp;
                    q[-2] = t6;
                    *(int *)q = tv;
                    q += 6;
                    o += 6;
                }
            }
            x++;
            t4++;
        }
        a = c;
        c = 0;
        t9++;
        row++;
        y++;
    }
    *(int *)(o + 4) = 0x200000;
    return (int *)(o + 6);
}
