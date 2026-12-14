/* z-ai/glm-5.3-flash, round 3 of 6: 14 word(s) differ */
#include "common.h"

extern int *D_800BCE60;
extern int D_800DDA18[];

void func_800CD8C8(void) {
    volatile int *p = D_800BCE60;
    int *q = D_800DDA18;
    int i = p[1];

    q[2] = q[i];
    i = p[1];
    q[8] = q[8] + 1;
    q[5] = q[i + 3];
}
