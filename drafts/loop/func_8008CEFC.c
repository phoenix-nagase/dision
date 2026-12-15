/* claude-sonnet-5-5, round 4 of 7: size differs: retail 580, built 552 (139 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800B7104[];

void func_8008CEFC(int *ot, char *obj, int n, int ang)
{
    int i;
    int step;
    int a;
    int e;
    unsigned *p;
    unsigned *q;
    short *v;
    unsigned w;

    if (n <= 0) return;
    q = (unsigned *)ot[1];
    p = q + 2;
    q[1] = 0xE1000240;
    q[0] = 0x01000000 | ((unsigned)p & 0xFFFFFF);
    v = (short *)(obj + 0x58);
    w = *(unsigned *)(obj + 0x54);
    *(int *)(obj + 0x58) = 0;
    v[2] = 0x1000;
    e = *(int *)((char *)D_800B7104 + ((ang * 2) & 0x3FFC));
    v[5] = 0x40;
    v[6] = e >> 16;
    v[4] = e;
    e = D_800B7104[ang & 0xFFF];
    v[9] = 0x96;
    v[10] = e >> 16;
    step = 0x1000 / n;
    v[8] = e;
    a = 0;
    i = 0;
    while (i < n) {
        a += step;
        p[6] = w;
        e = D_800B7104[a & 0xFFF];
        v[2] = e >> 16;
        v[0] = e;
        e = D_800B7104[(a + (ang >> 1)) & 0xFFF];
        v[6] = e >> 16;
        v[4] = e;
        e = D_800B7104[(a + ang) & 0xFFF];
        v[10] = e >> 16;
        v[8] = e;
        q = p + 9;
        p[0] = 0x08000000 | ((unsigned)q & 0xFFFFFF);
        p[1] = 0x3A242828;
        p[3] = 0x1C1F1F;
        p[5] = 0x50707;
        p[7] = 0x10303;
        p = q;
        i++;
    }
    p[0] = 0x01000000;
    p[1] = 0xE1000220;
    {
        unsigned *t = (unsigned *)(*(int *)ot + *(int *)(obj + 0x50) * 4);
        *t = (*t & 0xFF000000) | ((unsigned)ot[1] & 0xFFFFFF);
    }
    ot[1] = (int)(p + 2);
}
