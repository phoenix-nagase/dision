/* claude-sonnet-5-5, round 3 of 6: size differs: retail 752, built 756 (71 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_8002A79C();
extern int func_8002B588();
extern int func_8002BDB0();
char *D_800BCBBC;

int func_8002BEE4(unsigned char *a)
{
    char *g = D_800BCBBC;
    short *s0;
    int s1;
    int r;
    int t[2];
    int v;

    if (*(int *)(g + 0x178) != 0)
        return 0;
    s0 = *(short **)(a + 4);
    switch (a[1]) {
    case 0:
        if (s0[1] != 0)
            *(int *)(g + 0x164) = 0;
        else
            *(int *)(g + 0x164) = 255;
        func_800299D8(*(int *)(D_800BCBBC + 0x164), *(int *)(D_800BCBBC + 0x160));
        s1 = s0[0];
        if (*(int *)(a + 8) == 0)
            s1 &= -0x1001;
        *(int *)(D_800BCBBC + 0x174) = s1;
        r = func_8002995C(s1);
        t[0] = *(int *)r;
        t[1] = *(int *)(r + 4);
        t[1] += s0[3];
        v = (t[0] & 0x7FFFF) - (s0[3] >> (*(unsigned char *)(r + 3) & 7));
        t[0] = (t[0] & 0xFFF80000) | (v & 0x7FFFF);
        if ((t[0] & 0x7FFFF) < 0)
            t[0] &= 0xFFF80000;
        *(int *)(D_800BCBBC + 0x168) = 0;
        r = func_8002A79C(t, 0, 0, func_8002BDB0, (s1 & 0x1000) != 0 ? 0x1000 : 0);
        if (r != 1)
            return 0;
        if (s0[1] == 0) {
            a[1] = 2;
            return 0;
        }
        a[1] = r;
        *(int *)(D_800BCBBC + 0x170) = *(int *)((char *)D_800BCE60 + 0x20);
        return 0;
    case 1: {
        int d;
        if ((func_8002B588() & 0x1000000) != 0) {
            d = *(int *)((char *)D_800BCE60 + 0x20) - *(int *)(D_800BCBBC + 0x170);
            if (s0[2] != 0)
                d = d * 255 / s0[2];
            else
                d = d * 255 >> 7;
            if (d < 0)
                d = 0;
            if (d >= 0x100) {
                d = 255;
                a[1] = 2;
            }
            *(int *)(D_800BCBBC + 0x164) = d;
            func_800299D8(d, *(int *)(D_800BCBBC + 0x160));
        } else {
            *(int *)(D_800BCBBC + 0x170) = *(int *)((char *)D_800BCE60 + 0x20);
        }
        if (*(int *)(D_800BCBBC + 0x168) == 0)
            return 0;
        a[1] = 2;
        return 0;
    }
    case 2:
        if (*(int *)(g + 0x168) == 0)
            return 0;
        if (*(int *)(g + 0x16C) == -2) {
            a[1] = 0;
            return 0;
        }
        if (*(int *)(s0 + 4) == 0) {
            *(int *)(g + 0x174) = -1;
            return 1;
        }
        a[1] = 0;
        *(int *)(a + 4) = *(int *)(s0 + 4);
        return 0;
    }
    return 0;
}
