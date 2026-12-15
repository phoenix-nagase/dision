/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 168, built 172 (32 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char *D_800BCEC0;

int func_80050534(int idx)
{
    unsigned char *p = D_800BCEC0 + idx * 184;
    unsigned char c = p[0x3E];
    int r = 1;

    if (c == 0) {
        p[0x63] = 0;
        p[0x3E] = r;
    } else if (c == 1) {
        p[0x63] = 0xC;
        *(short *)(p + 0x7C) = -0x800;
        *(short *)(p + 0x78) = 0x800;
        *(short *)(p + 0x7A) = 0;
        r = 2;
        p[0x3E] = r;
    } else if (c == 2) {
        if (*(int *)p & 0x400000) {
            r = 3;
            p[0x3E] = r;
        }
    } else if (c == 3) {
        p[0x63] = 0;
        r = 8;
    } else {
        r = 8;
    }

    p[0x61] = r;
    return r;
}
