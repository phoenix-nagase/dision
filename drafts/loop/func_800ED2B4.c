/* claude-sonnet-5-5, round 5 of 7: 2 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112DB0;

void func_800ED2B4(void) {
    char *base;
    unsigned short *src;
    unsigned short *dst;
    int off;
    int t;

    base = D_80112DB0;
    src = *(unsigned short **)(base + 0x14);
    *(unsigned short **)(base + 0x14) = src + 8;
    off = ((short)src[0] << 5) + 0x1450;
    dst = (unsigned short *)(base + off);
    dst[0] = 1;
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4] + (short)src[6] / 2;
    t = src[5] + (short)src[7] / 2;
    dst[6] = 1;
    dst[7] = 2;
    dst[5] = t - 1;
    dst[8] = src[4];
    dst[9] = src[5];
    dst[10] = src[6];
    dst[11] = src[7];
}
