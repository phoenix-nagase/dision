/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 8 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern unsigned char D_800B0BD0[];

void func_80036130(void) {
    unsigned char *p;
    unsigned char *q;
    unsigned char *r;
    unsigned char *t;
    unsigned int b1;
    unsigned int b2;

    p = (unsigned char *)D_800BCE60;
    p[0x3A6] = p[0x3A6] + 1;

    q = (unsigned char *)D_800BCE60;
    b1 = q[0x3A6];
    q[0x3A6] = b1 % 37;

    r = (unsigned char *)D_800BCE60;
    b2 = r[0x3A6];
    t = D_800B0BD0 + b2 * 4;
    *(short *)(r + 0x38C) = t[2];
    *(short *)(r + 0x38E) = t[3];
}
