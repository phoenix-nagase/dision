/* claude-sonnet-5-5, round 1 of 2: size differs: retail 188, built 196 (39 word(s) differ word by word) */
#include "common.h"

int func_8009E09C(unsigned char *a)
{
    int v = a[0x45];
    int t = a[0x37];
    int i = v - 3;

    if (t == 0) {
        if (i < 6 && a[0x57 + i] == 0)
            return 0;
        if (i < a[0x34])
            return (*(unsigned char **)(a + 0x28))[i];
        return 0;
    }
    if (t == 0x4D) {
        if (i < a[0x36])
            return (*(unsigned char **)(a + 0x2C))[i];
        return 0xFF;
    }
    if (i < a[0x36])
        return (*(unsigned char **)(a + 0x2C))[i];
    return 0;
}
