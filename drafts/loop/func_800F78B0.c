/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 228, built 224 (53 word(s) differ word by word) */
#include "common.h"

extern unsigned char D_800BCE60[];

int func_800F78B0(void)
{
    int i, r, a, b, c;
    unsigned char *p;

    r = 0xF;
    p = D_800BCE60 + 1;
    for (i = 1; i < 0x38; i++, p++) {
        if (i == 0x13 || i == 0x31 || i == 0x36)
            continue;
        a = p[0xC1C];
        if (a == 0)
            a = 5;
        b = p[0xC58];
        if (b != 0 && b < a)
            a = b;
        c = p[0xC94];
        if (c != 0 && c < a)
            a = c;
        if (a == 5)
            return 0;
        if (a >= 2)
            r &= ~8;
        if (a >= 3)
            r &= ~4;
        if (a >= 4)
            r &= ~2;
    }
    return r;
}
