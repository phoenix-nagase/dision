/* claude-sonnet-5-5, round 2 of 5: size differs: retail 616, built 612 (121 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void func_800831D0(void *, void *, int, int);

int func_80047B00(int a0)
{
    int s0 = 0;
    char *s1 = (char *)D_800BCEC0 + a0 * 184;
    char *s3 = (char *)((int *)D_800BCE5C)[a0];
    char *p = (char *)D_800BCEF8 + a0 * 64;
    unsigned short *s4 = *(unsigned short **)(p + 0x20);
    char *s2;
    int v;

    if (s4 == 0)
        return 1;
    if (*(unsigned *)(s1 + 0xA0) >= *(unsigned *)((char *)s4 + 4)) {
        *(unsigned short *)(s1 + 0x5C) = 0;
        return 1;
    }
    switch (**(unsigned char **)(p + 0x18)) {
    case 0:
        v = (unsigned short)(*(unsigned short *)(s1 + 0xB4) - 0x801) < 0x17FF;
        break;
    case 1:
        v = (unsigned short)(*(unsigned short *)(s1 + 0xB4) - 0x101) < 0xEFF;
        break;
    case 2:
    case 3:
        v = *(short *)(s1 + 0xB4) < 0x1000;
        break;
    default:
        v = 0;
        break;
    }
    if (v)
        s0 = 1;

    switch (*s4) {
    case 1:
        if ((*(unsigned *)(s1 + 0x5C) & 0x41) == 0x40)
            s0++;
        break;
    case 2:
        if ((*(unsigned *)(s1 + 0x5C) & 0x43) == 0x40)
            s0++;
        break;
    case 3:
        if ((*(unsigned *)(s1 + 0x5C) & 0x27) == 0x20)
            s0++;
        break;
    case 4:
        if ((*(unsigned *)(s1 + 0x5C) & 0x41) == 0x40)
            s0++;
        break;
    case 6:
        if ((*(unsigned *)(s1 + 0x5C) & 0x13) == 0x10)
            s0++;
        break;
    case 5:
        if ((*(unsigned *)(s1 + 0x5C) & 0x50) == 0x50) {
            unsigned a2 = *(unsigned short *)(s1 + 0x5C);
            s2 = s3 + 8;
            if (a2 & 1)
                s0++;
            func_800831D0(s2, s3 + 0x18, (a2 & 0xF) << 6, 0);
            if ((*(unsigned short *)(s1 + 0x5C) & 0xF) == 0)
                func_8002F3C0(0xD, s2, 0);
        }
        break;
    default:
        break;
    }
    if (s0 == 2) {
        func_8006B034(*(int *)s3, (void *)(s3 + 8), (void *)(s3 + 0x38), *s4 - 1);
    } else {
        *(unsigned short *)(s1 + 0x5C) += 1;
    }
    return 0;
}
