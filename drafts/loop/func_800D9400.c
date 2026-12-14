/* z-ai/glm-5.3-flash, round 3 of 6: 12 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

void *func_800D9400(void *src, void *dest, u32 *ot)
{
    u8 *s = (u8 *)src;
    u8 *d = (u8 *)dest;
    u8 *ret = d;

    d[3] = 3;
    d[7] = 0x60;
    ret += 0x10;
    if (s[0xB] != 0) {
        d[7] = 0x62;
    } else {
        d[7] = 0x60;
    }
    d[4] = s[8];
    d[5] = s[9];
    d[6] = s[0xA];
    *(unsigned short *)&d[8] = *(unsigned short *)&s[0];
    *(unsigned short *)&d[0xA] = *(unsigned short *)&s[2];
    *(unsigned short *)&d[0xC] = *(unsigned short *)&s[4];
    *(unsigned short *)&d[0xE] = *(unsigned short *)&s[6];
    *(u32 *)d = (*(u32 *)d & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)d & 0xFFFFFF);
    return ret;
}
