/* claude-sonnet-5-5, round 3 of 6: size differs: retail 364, built 384 (73 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u_long *func_80084318(u_long *p, int a, int b, int c);

u_long *func_80084560(u_long *arg0, u_long *arg1, s32 arg2) {
    int n = arg2 >> 8;
    u_long *p;
    u_long *t;
    u_long *r;
    unsigned short *h;
    int i;

    if (n <= 0) {
        return arg1;
    }
    t = arg1 + 15;
    p = arg1 + 2;
    arg1[0] = (((u_long)p << 8) >> 8) | 0x01000000;
    arg1[1] = 0xE6000000;
    arg1[2] = (((u_long)t << 8) >> 8) | 0x0C000000;
    p[1] = 0xA0000000;
    p[2] = 0x010001D0;
    p[3] = 0x00010010;
    p[12] = 0x01000000;
    h = (unsigned short *)p;
    for (i = 0; i < 16; i++) {
        if (i < 16 - n) {
            h[8] = 0;
        } else {
            h[8] = 0x8000;
        }
        h++;
    }
    t[0] = (((u_long)(t + 4) << 8) >> 8) | 0x03000000;
    t[1] = 0xE1000238;
    t[2] = 0xE20C4318;
    t[3] = 0;
    r = func_80084318(t + 4, 0x401D, 0xFF88FF60, 0xF00140);
    r[1] = 0xE1000220;
    r[0] = 0x03000000;
    r[2] = 0xE2000000;
    r[3] = 0;
    r[0] = (r[0] & 0xFF000000) | (*arg0 & 0xFFFFFF);
    *arg0 = (*arg0 & 0xFF000000) | ((u_long)arg1 & 0xFFFFFF);
    return r + 4;
}
