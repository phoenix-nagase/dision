/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 196, built 200 (10 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

void *func_8003916C(void *p)
{
    struct { int w[3]; int pad_; unsigned short h[3]; } loc;
    unsigned int *wp = (unsigned int *)p;
    unsigned short *hp = (unsigned short *)p;
    unsigned int w;

    loc.w[0] = wp[3] << 12;
    loc.w[1] = wp[4] << 12;
    loc.w[2] = wp[5] << 12;
    loc.h[0] = hp[2];
    loc.h[1] = hp[3];
    loc.h[2] = hp[4];

    w = wp[0];
    if (((w >> 8) & 7) == 0) {
        if ((w >> 21) & 1) {
            func_8006C6B8((w >> 11) & 0x1F, 0x1801, &loc);
        } else {
            func_8006C740((w >> 11) & 0x1F, 0x1801);
        }
    }
    return (int *)wp + 6;
}
