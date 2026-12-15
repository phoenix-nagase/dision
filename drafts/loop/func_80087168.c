/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 180, built 184 (32 word(s) differ word by word) */
#include "common.h"

extern int D_800BCF90;
extern short *func_8007FDB4();

void func_80087168(int a0, int a1, int a2, int a3)
{
    short *s0;
    int t;

    s0 = func_8007FDB4(D_800BCF90 + 0x33C0, 1, 6);
    if (s0 != 0) {
        t = rand();
        s0[1] = (a3 & 0xFF) + (t & 3);
        s0[0] = 1;
        *(int *)&s0[2] = a0;
        *(int *)&s0[4] = a1;
        *(int *)&s0[6] = a2;
        s0[10] = 1;
        s0[11] = (a3 >> 16) + (t & 0xFF);
        *(int *)&s0[8] = 0x400;
    }
}
