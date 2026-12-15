/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: size differs: retail 284, built 296 (72 word(s) differ word by word) */
#include "common.h"

extern int D_801C4EE0[];

void func_80124348(void) {
    int i;
    int *p;

    for (i = 0, p = D_801C4EE0 + 4; i < 1000; p += 5, i++) {
        if (p[-3] == 0) continue;
        if (p[-2] != 0) goto B;
        if (p[-1] != 0) goto F;
        if (p[0] != 0) goto B;
        ((int (*)())p[-3])();
        continue;
    B:
        if (p[-1] != 0) goto F;
        if (p[0] != 0) goto C;
        ((int (*)())p[-3])(p[-2]);
        continue;
    F:
        if (p[0] != 0) goto C;
        ((int (*)())p[-3])(p[-2], p[-1]);
        continue;
    C:
        ((int (*)())p[-3])(p[-2], p[-1], p[0]);
    }
}
