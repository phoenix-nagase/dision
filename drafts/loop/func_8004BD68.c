/* z-ai/glm-5.3-flash, round 6 of 7: 5 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern short D_800B18C0[];
extern char D_800B18D4[];

void func_8004BD68(int a0, int a1, short *a2)
{
    int t;

    a2[0] = 0;
    a2[1] = 0;
    t = (a0 - 2) * 8;
    a2[2] = D_800B18C0[*(unsigned char *)&D_800B18D4[a1 + t]];
}
