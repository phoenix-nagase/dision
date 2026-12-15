/* z-ai/glm-5.3-flash, round 1 of 4: 42 word(s) differ */
#include "common.h"

extern void *D_80112DB0;

void func_800ED2B4(void) {
    short *src;
    short *dst;
    unsigned short *u;
    int t;

    src = *(short **)((char *)D_80112DB0 + 0x14);
    *(short **)((char *)D_80112DB0 + 0x14) = src + 8;
    dst = (short *)((char *)D_80112DB0 + (*src << 5) + 0x1450);
    u = (unsigned short *)src;
    dst[0] = src[0];
    dst[1] = u[1];
    dst[2] = u[2];
    dst[3] = u[3];
    t = (short)u[6];
    dst[4] = u[4] + t / 2;
    dst[6] = 1;
    dst[7] = 2;
    t = (short)u[7];
    dst[5] = u[5] + t / 2 - 1;
    dst[8] = u[4];
    dst[9] = u[5];
    dst[10] = u[6];
    dst[11] = u[7];
}
