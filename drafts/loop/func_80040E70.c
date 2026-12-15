/* claude-sonnet-5-5, round 2 of 5: size differs: retail 688, built 784 (196 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern unsigned char D_800BCEC8;
extern unsigned char D_800BCEC9;
extern short D_800BCECA;
extern short D_800BCECC;
extern short D_800BCECE;
typedef struct { int a; int b; int n8; int nC; } PrimCtl;
extern PrimCtl *D_800BCFB8;
extern char *D_800BCFBC;

#define PRIM16(X0,Y0,X1,Y1) \
    p[4] = 255; p[5] = 0; p[6] = 0; \
    *(short *)(p + 8) = (X0); *(short *)(p + 10) = (Y0); \
    *(short *)(p + 12) = (X1); *(short *)(p + 14) = (Y1); \
    D_800BCFB8->n8++; p += 16;

void func_80040E70(void)
{
    short w, x, y;
    int h, q;
    unsigned char *p;

    if (D_800BCEC8 == 0)
        return;
    w = D_800BCECA;
    x = D_800BCECC;
    y = D_800BCECE;
    if (D_800BCEC9 < 0x20) {
        h = w >> 3;
        p = (unsigned char *)D_800BCFBC + D_800BCFB8->nC * 24 + 0x408;
        p[4] = 255; p[5] = 0; p[6] = 0;
        *(short *)(p + 8) = x;
        *(short *)(p + 10) = y - h;
        *(short *)(p + 12) = x + h;
        *(short *)(p + 14) = y;
        *(short *)(p + 16) = x;
        *(short *)(p + 18) = y + h;
        D_800BCFB8->nC++;
        p += 24;
        p[4] = 255; p[5] = 0; p[6] = 0;
        *(short *)(p + 8) = x;
        *(short *)(p + 10) = y - h;
        *(short *)(p + 12) = x - h;
        *(short *)(p + 14) = y;
        *(short *)(p + 16) = x;
        *(short *)(p + 18) = y + h;
        D_800BCFB8->nC++;
    } else {
        h = w >> 3;
        q = w >> 2;
        p = (unsigned char *)D_800BCFBC + D_800BCFB8->n8 * 16 + 8;
        PRIM16(x, y - h, x, y - q)
        PRIM16(x, y + h, x, y + q)
        PRIM16(x - h, y, x - q, y)
        PRIM16(x + h, y, x + q, y)
        PRIM16(x - q, y - h, x + q, y - h)
        PRIM16(x - q, y + h, x + q, y + h)
        PRIM16(x - h, y - q, x - h, y + q)
        PRIM16(x + h, y - q, x + h, y + q)
    }
}
