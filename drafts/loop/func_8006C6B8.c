/* z-ai/glm-5.3-flash, round 1 of 4: 27 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BD080[];

void func_8006C6B8(int idx, int val, int *src)
{
    char *p = D_800BD080 + 0xC8 + idx * 100;
    *(int *)(D_800BD080 + 0x1548) |= 1 << idx;
    p[0x34] = val;
    p[0x35] = val >> 8;
    *(int *)(p + 0x1C) = src[0];
    *(int *)(p + 0x20) = src[1];
    *(int *)(p + 0x24) = src[2];
    *(short *)(p + 0x2C) = *(unsigned short *)(src + 4);
    *(short *)(p + 0x2E) = *(unsigned short *)((char *)(src + 4) + 2);
    *(short *)(p + 0x30) = *(unsigned short *)((char *)(src + 4) + 4);
}
