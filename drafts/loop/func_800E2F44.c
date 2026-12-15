/* claude-sonnet-5-5, round 2 of 5: size differs: retail 352, built 360 (84 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char D_80112DF0[];
extern char D_800CCD1C[];
extern void func_800ADFB8(char *fmt, int v);

void func_800E2F44(void)
{
    char *base;
    char *s1;
    unsigned short *src;
    unsigned short *dst;
    char *a0;
    char *q;
    int i;
    int j;

    base = D_800BCE60 + 0x95C;
    s1 = *(char **)(*(char **)D_80112DF0 + 0x314);
    func_800ADFB8(D_800CCD1C, (int)s1);
    *(int *)(s1 + 0x114) = *(int *)(base + 0x6D0);
    *(unsigned char *)(s1 + 0x113) = *(unsigned char *)(D_800BCE60 + 0x38C);
    *(unsigned char *)(s1 + 0x112) = *(unsigned char *)(D_800BCE60 + 0x394);
    src = (unsigned short *)base;
    dst = (unsigned short *)s1;
    a0 = base;
    for (i = 0; i < 0x3C; i++) {
        dst[2] = src[0x124];
        *(unsigned char *)(s1 + i + 0x9A) = *(unsigned char *)(a0 + 0x4F0);
        *(unsigned char *)(s1 + i + 0xD6) = *(unsigned char *)(a0 + 0x5E0);
        *(unsigned char *)(s1 + 0x118) = *(unsigned char *)(D_800BCE60 + 0x38E);
        *(unsigned char *)(s1 + 0x119) = *(unsigned char *)(D_800BCE60 + 0x3A9);
        *(unsigned char *)(s1 + 0x11A) = *(unsigned char *)(D_800BCE60 + 0x3AA);
        *(unsigned char *)(s1 + 0x11B) = *(unsigned char *)(D_800BCE60 + 0x3AB);
        src++;
        dst++;
        a0 += 4;
    }
    j = 1;
    q = base;
    for (i = 0; i < 0x1E; i++) {
        unsigned char lo = *(unsigned char *)(q + 0x3B0);
        unsigned char hi = *(unsigned char *)(base + j + 0x3B0);
        j += 2;
        q += 2;
        *(unsigned char *)(s1 + i + 0x7C) = (lo & 0xF) | ((hi & 0xF) << 4);
    }
    for (i = 99; i >= 0; i--) {
        *(unsigned char *)(s1 + i + 0x11C) = 0;
    }
}
