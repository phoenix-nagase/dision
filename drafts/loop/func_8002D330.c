/* z-ai/glm-5.3-flash, round 2 of 5: 48 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *D_800BCE88;
extern int D_800BCD90[];

u32 *func_8002D330(volatile u32 *p, u32 *buf)
{
    volatile u8 *flags = D_800BCE88;
    int size;

    if (flags[4] == 0)
        return buf;

    size = D_800BCD90[0] == 1 ? 0x1D6 : 0xD6;

    buf[0] = 0x05000000;
    buf[1] = 0x01000000;
    buf[2] = 0x80000000;
    buf[5] = 0xFF000000;
    buf[4] = (size << 16) | 0x36;
    buf[3] = (((flags[4] - 1) * 5) << 17) | 0x240;

    *(volatile u32 *)&buf[0] = (buf[0] & 0xFF000000) | (*p & 0xFFFFFF);
    *p = (*p & 0xFF000000) | ((u32)buf & 0xFFFFFF);

    return buf;
}
