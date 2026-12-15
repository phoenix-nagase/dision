/* claude-sonnet-5-5, round 1 of 4: 12 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

u8 *func_800D9024(u8 *src, u8 *dest, u32 *ot)
{
    u8 *s;
    u8 *r;
    u8 *d;

    s = src;
    r = dest;
    d = r;
    d[3] = 3;
    d[7] = 0x40;
    r += 0x10;
    if (s[0xB]) {
        d[7] = 0x42;
    } else {
        d[7] = 0x40;
    }
    d[4] = s[8];
    d[5] = s[9];
    d[6] = s[0xA];
    *(u16 *)(d + 8) = *(u16 *)(s + 0);
    *(u16 *)(d + 0xA) = *(u16 *)(s + 2);
    *(u16 *)(d + 0xC) = *(u16 *)(s + 4);
    *(u16 *)(d + 0xE) = *(u16 *)(s + 6);
    *(u32 *)d = (*(u32 *)d & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)d & 0xFFFFFF);
    return r;
}
