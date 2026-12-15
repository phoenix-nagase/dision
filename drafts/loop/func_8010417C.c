/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 156, built 152 (36 word(s) differ word by word) */
#include "common.h"

extern unsigned char D_80112DC8[];

int func_8010417C(int a0, int a1, short a2)
{
    int a3 = a0;
    int v1 = a1;

    if (a2 == 1) {
        a3 = a0 + 1;
    }
    if (a2 == 2) {
        v1 = a1 + 1;
    }
    if (a2 == 3) {
        a3 = a3 + 1;
        v1 = v1 + 1;
    }

    a0 = (short)a3;
    v1 = (short)v1 + 0x80;
    a0 += v1 * 258 + 0x80;
    a0 = (a0 + ((unsigned)a0 >> 31)) << 15 >> 16;

    return ((D_80112DC8[a0] >> ((a3 & 1) << 2)) & 0xF) << 7;
}
