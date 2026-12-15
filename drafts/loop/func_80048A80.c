/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 84, built 88 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

int func_80048A80(void) {
    unsigned char *p = (unsigned char *)D_800BCE60;
    int i = p[0x3C2] - 1;
    unsigned char *q;

    if (i < 0) {
        return -1;
    }
    q = p + i * 8 + 0x748;
    for (;;) {
        if (q[1] != 0) {
            i--;
            if (i >= 0) {
                q -= 8;
                continue;
            }
            return -1;
        }
        return q[6];
    }
}
