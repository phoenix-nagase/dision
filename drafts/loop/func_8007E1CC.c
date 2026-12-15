/* z-ai/glm-5.3-flash, round 3 of 6: 22 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007E1CC(int a0, int a1, u8 *src)
{
    int pad[8];
    u32 *prim;
    u32 v;
    u16 h1;
    int w0;
    u16 h2;
    u16 h3;

    prim = (u32 *)func_8007DF28(4);
    if (a0 != 0)
        return;

    v = prim[0] & ~0xF;
    v |= 4;
    v &= ~0x70;
    v |= 0x10;
    v &= ~0x180;
    v &= ~0x7E00;
    v |= (a1 & 0x3F) << 9;
    prim[0] = v;

    h1 = *(u16 *)(src + 0x10);
    w0 = *(int *)(src + 0);
    h2 = *(u16 *)(src + 0x12);
    h3 = *(u16 *)(src + 0x14);

    prim[1] = ((h1 >> 2) & 0xFFF) | ((w0 >> 12) << 12);
    prim[2] = ((h2 >> 2) & 0xFFF) | ((*(int *)(src + 4) >> 12) << 12);
    prim[3] = ((h3 >> 2) & 0xFFF) | ((*(int *)(src + 8) >> 12) << 12);
}
