/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 84, built 88 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BD048;

int func_80056AC8(short *dst) {
    unsigned char *base = D_800BD048;
    int i = (base[2] == 0);
    unsigned short *p = (unsigned short *)(base + i * 8);
    dst[0] = p[0xC];
    dst[1] = p[0xD];
    dst[2] = *(unsigned short *)(base + 0x1C);
    dst[3] = *(unsigned short *)(base + 0x1E);
    return 1;
}
