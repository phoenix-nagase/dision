/* z-ai/glm-5.3-flash, round 4 of 7: 7 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

u8 *func_800D9140(u8 *src, u8 *dest, u32 *arg)
{
    u8 *p;
    u32 v;

    p = dest;
    dest[3] = 5;
    dest[7] = 0x48;
    *(u32 *)(dest + 0x14) = 0x55555555;
    p += 0x18;
    if (src[0xF])
    {
        dest[7] |= 2;
    }
    else
    {
        dest[7] &= 0xFD;
    }
    v = *(u32 *)dest;
    dest[4] = src[0xC];
    dest[5] = src[0xD];
    dest[6] = src[0xE];
    *(u16 *)(dest + 0x8) = *(u16 *)(src + 0x0);
    *(u16 *)(dest + 0xA) = *(u16 *)(src + 0x2);
    *(u16 *)(dest + 0xC) = *(u16 *)(src + 0x4);
    *(u16 *)(dest + 0xE) = *(u16 *)(src + 0x6);
    *(u16 *)(dest + 0x10) = *(u16 *)(src + 0x8);
    *(u16 *)(dest + 0x12) = *(u16 *)(src + 0xA);
    *(u32 *)dest = (v & 0xFF000000) | (*(u32 *)arg & 0xFFFFFF);
    *arg = (*arg & 0xFF000000) | ((u32)dest & 0xFFFFFF);
    return p;
}
