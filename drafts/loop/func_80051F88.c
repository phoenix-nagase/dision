/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 120, built 124 (31 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern u32 *D_800BCE4C[];
extern u32 D_800C6FD0[];
extern u8 D_800C70D0[];

void func_80051F88(int idx)
{
    u32 *p;

    p = D_800BCE4C[idx];
    *p = *p & 0xFFFEFFFF;
    *p = *p & 0xFFFF7FFF;
    *p = *p & -0x401;
    idx += 0x20;
    D_800C6FD0[idx] = (D_800C6FD0[idx] & 0xFF000000) | 0x4;
    D_800C70D0[idx] = 0x96;
}
