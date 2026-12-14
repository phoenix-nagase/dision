/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 152, built 160 (36 word(s) differ word by word) */
#include "common.h"

extern int D_801C4EE0[];

void func_80124188(int a, int b, int c, int d, int e)
{
    int i;
    int *p;
    int *q;

    p = D_801C4EE0;
    q = D_801C4EE0 + 4;
    for (i = 0; i < 0x3E8; i++, p += 5, q += 5) {
        if (p[0] == a && q[-3] == b && q[-2] == c && q[-1] == d && q[0] == e) {
            p[0] = 0;
            q[-3] = 0;
            q[-2] = 0;
            q[-1] = 0;
            q[0] = 0;
            return;
        }
    }
}
