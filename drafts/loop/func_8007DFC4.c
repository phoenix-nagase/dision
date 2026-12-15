/* claude-sonnet-5-5, round 3 of 6: 80 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007DFC4(s32 a, s32 b, s32 c, s32 d)
{
    int pad[2];
    u32 *p;
    u32 v;
    int one = 1;

    p = (u32 *)func_8007DF28(one);
    switch (a) {
    case 0:
        *p = 1;
        break;
    case 1:
        v = *p;
        v = (v & ~0xF) | one;
        v &= ~0x70;
        v &= ~0x380;
        v |= (a & 7) << 7;
        v &= 0xFFFF03FF;
        v |= (b & 0x3F) << 10;
        v &= 0xFFFEFFFF;
        v |= (c & 1) << 16;
        v &= 0x1FFFF;
        *p = v;
        break;
    case 2:
        v = *p;
        v = (v & ~0xF) | one;
        v &= ~0x70;
        v &= ~0x380;
        v |= (a & 7) << 7;
        v &= 0xFFFF03FF;
        v |= (b & 0x3F) << 10;
        *p = v;
        ((u8 *)p)[2] = c;
        ((u8 *)p)[3] = d;
        break;
    case 3:
        v = *p;
        v = (v & ~0xF) | one;
        v &= ~0x70;
        v &= ~0x380;
        v |= (a & 7) << 7;
        v &= 0xFFFF03FF;
        v |= (b & 0x3F) << 10;
        v = (v & 0xFF81) | ((c & 0x7FFF) << 16);
        *p = v;
        break;
    case 4:
        v = *p;
        v = (v & ~0xF) | one;
        v &= ~0x70;
        v &= ~0x380;
        v |= (a & 7) << 7;
        *p = v;
        if (b < 0)
            b = 0;
        v = (v & 0xFFFF03FF) | ((b & 0x3F) << 10);
        *p = v;
        ((u16 *)p)[1] = 0;
        break;
    }
}
