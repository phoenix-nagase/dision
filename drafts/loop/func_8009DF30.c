/* claude-sonnet-5-5, round 1 of 2: size differs: retail 104, built 100 (23 word(s) differ word by word) */
#include "common.h"

void func_8009DF30(unsigned char *p)
{
    int i;
    unsigned char *q;

    if (p[0x49] != 0) {
        q = p + 0x5D;
        p[0x49] = 0;
        p[0x46] = 0;
        *(short *)(p + 0xE6) = 0;
        *(int *)(p + 0x14) = 0;
        *(int *)(p + 0x18) = 0;
        p[0xE3] = 0;
        p[0xE4] = 0;
        *(short *)(p + 0xE6) = 0;
        p[0xE9] = 0;
        p[0xEA] = 0;
        *(int *)(p + 0) = 0;
        *(int *)(p + 4) = 0;
        *(int *)(p + 8) = 0;
        i = 5;
        do {
            *q = 0xFF;
            i--;
            q++;
        } while (i >= 0);
    }
}
