/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 200, built 204 (50 word(s) differ word by word) */
#include "common.h"

extern int *D_80112DC0;

void func_800DEECC(void)
{
    int *p;
    int i;
    short *a2;
    short *a0;

    p = D_80112DC0;
    for (i = 0; i < 16; i++) {
        a2 = (short *)(i * 2 + p[0x16]);
        if (*a2 == 1) {
            a0 = (short *)(i * 2 + p[0x14]);
            if (*a0 < *(short *)(i * 2 + p[0x15])) {
                *(unsigned short *)a0 = *(unsigned short *)a0 + 1;
            } else {
                *a2 = 2;
            }
        }
        a2 = (short *)(i * 2 + p[0x16]);
        if (*a2 == 3) {
            a0 = (short *)(i * 2 + p[0x14]);
            if (*a0 > 0) {
                *(unsigned short *)a0 = *(unsigned short *)a0 - 1;
            } else {
                *a2 = 0;
            }
        }
    }
}
