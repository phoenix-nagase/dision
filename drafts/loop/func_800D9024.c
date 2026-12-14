/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 196, built 188 (44 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

u8 *func_800D9024(u8 *src, u8 *dest, u32 *ot)
{
    u8 *d;

    d = dest;
    dest += 0x10;
    d[3] = 3;
    d[7] = 0x40;
    d[7] = src[0xB] ? 0x42 : 0x40;
    d[4] = src[8];
    d[5] = src[9];
    d[6] = src[0xA];
    *(u16 *)(d + 8) = *(u16 *)(src + 0);
    *(u16 *)(d + 0xA) = *(u16 *)(src + 2);
    *(u16 *)(d + 0xC) = *(u16 *)(src + 4);
    *(u16 *)(d + 0xE) = *(u16 *)(src + 6);
    *(u32 *)d = (*(u32 *)d & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | (*(u32 *)d & 0xFFFFFF);
    return dest;
}
