/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 236, built 240 (57 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern char *D_800BCE5C;

void func_8004856C(void)
{
    unsigned char *a1;
    char *q;
    int t;

    a1 = (unsigned char *)D_800BCE60 + 0x3B8;
    a1[0] = 0;
    a1[1] = 0;
    *(short *)(a1 + 2) = 0;
    a1[4] = *(unsigned char *)((char *)D_800BCE60 + 0x38C);
    a1[5] = *(unsigned char *)((char *)D_800BCE60 + 0x38C);
    a1[0xB] = 4;
    a1[0xA] = 0;
    *(short *)(a1 + 8) = 0;
    *(unsigned char *)((char *)D_800BCE60 + 0x956) = 0;

    q = D_800BCE5C;
    t = (*(int *)(q + 8) >> 12) + 0x40000;
    t >>= 11;
    if (t < 0) t = 0;
    if (t >= 0x100) t = 0xFF;
    *(unsigned char *)(a1 + 0xC + (*(short *)(a1 + 8)) * 2) = t;

    t = (*(int *)(q + 0x10) >> 12) + 0x40000;
    t >>= 11;
    if (t < 0) t = 0;
    if (t >= 0x100) t = 0xFF;
    *(unsigned char *)(a1 + 0xD + (*(short *)(a1 + 8)) * 2) = t;
}
