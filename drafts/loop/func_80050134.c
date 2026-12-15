/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 80, built 84 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEC0;

void func_80050134(int i)
{
    char *p = (char *)D_800BCEC0 + i * 184;

    if (p[0x3E] == 0) {
        *(short *)(p + 0x80) = 0;
        *(short *)(p + 0x82) = 0;
        *(short *)(p + 0x84) = 0;
        p[0x3E] = 1;
    }
    p[0x61] = 8;
    p[0x63] = 0;
}
