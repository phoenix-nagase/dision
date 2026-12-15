/* claude-sonnet-5-5, round 1 of 4: 110 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800104AC[];

int func_8006EC70(int a0, int *a1, int *a2, int *a3)
{
    int t0 = -0xC350;
    int t4 = 0x52000;
    int t5 = 0x1E000;
    int t2, t1, t3, v0, v1, r, x, y;

    t2 = a0 >> 12;
    if (t2 > 0)
        t2 = 0;
    if (t2 < t0) {
        t2 = -0xC350;
    }
    v0 = -((t2 - t0) << 14);
    t1 = v0 / t0;
    t3 = t1 * 0x7000;
    v0 = t1 * 5;
    t1 = (t2 << 14) / t0;
    x = D_800104AC[((v0 >> 2) & 0x7FFE) / 2] * 0x1C00;
    y = D_800104AC[(t1 & 0x7FFE) / 2] * 0xB800;
    t3 = (t3 >> 14) + t4 + (x >> 13);
    r = ((t1 * 0xB800) >> 12) + 0xD000 - (y >> 14);
    v1 = r + 0x4A000;
    if (v1 < t3)
        t3 = v1;
    v1 = ((t2 + 0x927C) << 12) / -0x30D4;
    *a1 = r;
    *a3 = t3;
    *a2 = ((t1 * 0xA200) >> 12) + t5;
    t1 = 0x1000 - v1;
    if (t1 > 0x1000)
        t1 = 0x1000;
    return t1;
}
