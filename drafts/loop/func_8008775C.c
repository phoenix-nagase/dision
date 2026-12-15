/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 160, built 164 (33 word(s) differ word by word) */
#include "common.h"

extern void *D_800BCF90;
extern void *func_8007FDB4();

void func_8008775C(int a0, int a1, int a2)
{
    short *p;
    int r;

    p = func_8007FDB4(D_800BCF90 + 0x600, 3, 7);
    if (p == 0)
        return;
    r = rand();
    p[0] = -1;
    p[1] = (r & 7) + 0x14;
    *(int *)&p[2] = a0;
    *(int *)&p[4] = a1;
    *(int *)&p[6] = a2;
    p[0xB] = 0;
    p[0xC] = 0x100;
    p[0xD] = (r & 0x7F) + 0xDC;
}
