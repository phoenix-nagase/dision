/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 68, built 72 (7 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

int func_800296F0(void)
{
    char *s;
    int v;

    s = func_8002939C(0xA1);
    v = 1;
    if (s != 0) {
        s[0] = v;
        v = rand();
        v = (v & 0x3F) + 0x61;
        s[2] = v;
    }
    return v;
}
