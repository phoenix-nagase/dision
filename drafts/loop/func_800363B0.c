/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 144, built 152 (37 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

u32 *func_800363B0(u32 *a0, u32 *a1, unsigned short a2, short a3,
                   unsigned short a4, short a5, unsigned short a6, short a7)
{
    u32 m = 0xFFFFFF;

    a1[0] = 0x05000000;
    a1[1] = 0x01000000;
    a1[2] = 0x80000000;
    a1[3] = a2 | (a3 << 16);
    a1[4] = a4 | (a5 << 16);
    a1[5] = a6 | (a7 << 16);
    a1[0] = (a1[0] & 0xFF000000) | (a0[0] & m);
    a0[0] = (a0[0] & 0xFF000000) | ((u32)a1 & m);
    return a1 + 6;
}
