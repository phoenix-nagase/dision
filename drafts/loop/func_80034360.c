/* z-ai/glm-5.3-flash, round 3 of 6: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

u8 *func_80034360(short a0, short a1, u32 *a2, u8 *a3, u32 *p, int b)
{
    *(u32 *)(a3 + 4) = (b | (b << 8) | (b << 16)) | 0x66000000;
    *(short *)(a3 + 8) = a0;
    *(short *)(a3 + 0xA) = a1;
    *(u32 *)(a3 + 0xC) = p[0];
    *(u32 *)(a3 + 0x10) = p[1];
    *(u32 *)(a3 + 0) = *a2 | 0x4000000;
    *a2 = ((u32)a3 << 8) >> 8;
    return a3 + 0x14;
}
