/* claude-sonnet-5-5, round 5 of 7: 92 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u16 D_800104AC[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    char pad10[4];
    s16 f14;
    s16 f16;
    s16 f18;
    char pad1A[2];
    s32 f1C;
    s32 f20;
} Unk8007A3B4;

int func_8007A3B4(s32 **a0, Unk8007A3B4 *a1, int a2) {
    int r = 0;
    int t, h, y, n;
    s32 *p;

    if (a1->f0 != 0) {
        if (a1->f0 != 1) return 0;
    } else {
        a1->f1C = 0;
        if (a2 > 0) {
            a1->f20 = a2;
        } else {
            a1->f20 = 150;
        }
        a1->f0 = 1;
    }
    t = (a1->f1C << 14) / a1->f20;
    if (t > 0x1000) t = 0x1000;
    h = (short)D_800104AC[(t * 2 - 0x1000) & 0x3FFF];
    h = (h >> 3) + 0x800;
    p = *a0;
    y = ((D_800BCE54->f28->f28 - 1000) >> 1) + (p[1] >> 12);
    if (y < 0) y = 0;
    if (y > 0x7FFF) y = 0x7FFF;
    a1->f4 = p[0];
    y = ((y * h) >> 12) + 200;
    a1->f8 = (*a0)[1] - (y << 12);
    p = *a0;
    n = a1->f1C;
    a1->f14 = -0x1000;
    a1->f16 = 0;
    a1->f18 = 0;
    n = n + 1;
    a1->f1C = n;
    a1->fC = p[2];
    if (a2 > 0) {
        if (n >= a1->f20) {
            r = 1;
        }
    }
    return r;
}
