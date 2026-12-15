/* claude-sonnet-5-5, round 1 of 2: 24 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

u_long *func_800363B0(int a0, u_long *a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    u_long *ot = (u_long *)a0;

    a1[0] = 0x05000000;
    a1[1] = 0x01000000;
    a1[3] = (a2 & 0xFFFF) | (a3 << 16);
    a1[2] = 0x80000000;
    a1[4] = (a4 & 0xFFFF) | (a5 << 16);
    a1[5] = (a6 & 0xFFFF) | (a7 << 16);
    a1[0] = (a1[0] & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u_long)a1 & 0xFFFFFF);
    return a1 + 6;
}
