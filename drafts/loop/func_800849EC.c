/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 128, built 136 (34 word(s) differ word by word) */
#include "common.h"

extern int D_800BCF90[];

void func_800849EC(void) {
    int *p;
    char *q;
    int i;

    p = D_800BCF90;
    for (i = 0; i < 3; i++) {
        p[0x180] = 0;
        p[0x423] = 0;
        p++;
    }

    p = D_800BCF90 + 9;
    i = 9;
    do {
        p[0x426] = 0;
        p--;
    } while (--i >= 0);

    q = (char *)D_800BCF90 + 0x26C;
    i = 0x1F;
    do {
        *(int *)(q + 0x36D8) = 0;
        q -= 0x14;
    } while (--i >= 0);

    p = D_800BCF90;
    p[0xCF0] = 0;
    p[0xE52] = 0;
    p[0xE53] = 0;
    p[0xE59] = 0;
    p[0xECA] = 0;
}
