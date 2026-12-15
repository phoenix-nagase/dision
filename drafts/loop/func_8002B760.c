/* claude-sonnet-5-5, round 3 of 6: size differs: retail 652, built 688 (158 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct CdS {
    int w;
    int h;
    int pad8;
    int total;
    int base1;
    int base2;
    int cur;
    unsigned char *p1;
    int p2;
    int last;
    int cnt;
    unsigned char *q1;
    int q2;
    int counter;
} CdS;

extern CdS *D_800BCBB4;
extern int CdGetSector(void *, int);

void func_8002B760(void)
{
    unsigned char *s0 = D_800BCBB4->q1;
    int s1, s2, i;
    unsigned char *a3;

    if (s0[0] == 2 || s0[0] == 4)
        return;
    CdGetSector(s0, D_800BCBB4->w);
    if (s0[0] != 1) {
        s0[0] = 0;
        return;
    }
    if (D_800BCBB4->last == *(unsigned short *)(s0 + 6))
        goto same;
    if (s0[1] != 0)
        return;
    a3 = D_800BCBB4->p1;
    D_800BCBB4->q1 = a3;
    D_800BCBB4->q2 = D_800BCBB4->p2;
    if (D_800BCBB4->cur + s0[2] > D_800BCBB4->total) {
        s0[0] = 4;
        D_800BCBB4->p1 = (unsigned char *)D_800BCBB4->base1;
        D_800BCBB4->cur = 0;
        D_800BCBB4->q1 = D_800BCBB4->p1;
        a3 = D_800BCBB4->q1;
        D_800BCBB4->p2 = D_800BCBB4->base2;
        D_800BCBB4->q2 = D_800BCBB4->base2;
        if (a3[0] == 2)
            return;
    }
    D_800BCBB4->last = *(unsigned short *)(s0 + 6);
    if (s0 != a3) {
        int *src = (int *)s0;
        int *dst = (int *)a3;
        s0 = D_800BCBB4->p1;
        for (i = 0; i < D_800BCBB4->w; i++)
            *dst++ = *src++;
    }
    goto rest;
same:
    if (D_800BCBB4->cnt + 1 != s0[1])
        return;
rest:
    s1 = D_800BCBB4->h;
    s2 = D_800BCBB4->w;
    D_800BCBB4->cnt = s0[1];
    CdGetSector((void *)D_800BCBB4->q2, s1);
    if (D_800BCBB4->cnt + 1 == s0[2]) {
        unsigned char *p = D_800BCBB4->p1;
        int q = D_800BCBB4->p2;
        for (i = 0; i < D_800BCBB4->cnt + 1; i++) {
            *p = 2;
            p += s2 * 4;
            q += s1 * 4;
        }
        D_800BCBB4->counter = D_800BCBB4->counter + 1;
        D_800BCBB4->cur = D_800BCBB4->cur + s0[2];
        if (D_800BCBB4->cur < D_800BCBB4->total) {
            D_800BCBB4->p1 = p;
            D_800BCBB4->p2 = q;
        } else {
            D_800BCBB4->cur = 0;
            D_800BCBB4->p1 = (unsigned char *)D_800BCBB4->base1;
            D_800BCBB4->p2 = D_800BCBB4->base2;
        }
        D_800BCBB4->q1 = D_800BCBB4->p1;
        D_800BCBB4->q2 = D_800BCBB4->p2;
    } else {
        D_800BCBB4->q1 += s2 * 4;
        D_800BCBB4->q2 += s1 * 4;
    }
}
