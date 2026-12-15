/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 180, built 176 (35 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *func_8007DF28(int);

void func_8007ECE8(char arg, int *src)
{
    u32 *p;
    u32 f;
    int x, y, z;

    p = (u32 *)func_8007DF28(3);
    ((u8 *)p)[4] = arg;
    f = p[0];
    f = (f & ~0x10) | 0x3;
    f = (f & ~0x70) | 0x30;
    f = f & ~0x180;
    p[0] = f;
    x = f & 0xFFF;
    y = p[1] & 0xFFF;
    z = p[2] & 0xFFF;
    x |= (src[0] >> 12) << 12;
    y |= (src[1] >> 12) << 12;
    z |= (src[2] >> 12) << 12;
    p[0] = x;
    p[1] = y;
    p[2] = z;
}
