/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 196, built 208 (52 word(s) differ word by word) */
#include "common.h"

extern char D_800BCEF8[];
extern char D_800BCEC0[];
extern char D_800BCF48[];

typedef struct { int w[4]; } S4;

int func_80046928(int a0)
{
    int idx;
    char *p;
    char *q;
    char *e;
    int n;
    int c;

    idx = a0 * 184;
    p = D_800BCEF8 + a0 * 64;
    q = D_800BCEC0 + idx;
    n = *(int *)(p + 0x24);
    if (n >= 7)
        return 1;
    n = n + 1;
    c = *(unsigned char *)(p + 0x28 + n);
    if (c == 0xFF)
        return 1;
    e = D_800BCF48 + c * 32;
    *(int *)(p + 0x24) = n;
    *(char **)(p + 0x30) = e;
    *(unsigned char *)(q + 0x1C) = *(unsigned char *)(e + 0);
    *(unsigned char *)(q + 0x1D) = 0;
    *(unsigned char *)(q + 0x1E) = 0;
    *(unsigned char *)(q + 0x1F) = *(unsigned char *)(e + 1);
    *(S4 *)(q + 0x20) = *(S4 *)(e + 0x8);
    *(int *)(q + 0x30) = *(int *)(e + 0x18);
    *(int *)(q + 0x34) = *(int *)(e + 0x1C);
    return 0;
}
