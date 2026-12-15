/* claude-sonnet-5-5, round 2 of 5: size differs: retail 644, built 620 (158 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;
extern s8 *D_800BD0B0;
extern SVECTOR D_800B4124[];
extern int func_8007BC88(int, void *);
extern void func_8007BE3C(int, void *);

void func_8007C9E8(void) {
    int i;
    char *a;
    char *b;
    int mask;
    s32 *out;
    s32 x, y, z;
    s32 tx, ty, tz;
    int k;

    a = D_800BD080 + 0xC8;
    b = D_800BD080 + 0xEC;
    mask = *(s32 *)(D_800BD080 + 0x1548);
    for (i = 0; i < 0x20; i++, a += 0xA4, b += 0xA4) {
        if ((~mask & (1 << i)) || !(*(u8 *)(b + 0x11) & 8)) {
            D_800BD0B0[i + 0x12104] = -1;
            continue;
        }
        func_80030778((SVECTOR *)(a + 0x2C), (MATRIX *)0x1F800000);
        out = (s32 *)0x1F800020;
        gte_SetRotMatrix((MATRIX *)0x1F800000);
        tx = *(s32 *)(b - 8);
        ty = *(s32 *)(b - 4);
        tz = *(s32 *)(b);
        for (k = 0; k < 4; k++) {
            gte_ldv0(&D_800B4124[k]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stlvnl0(&x);
            gte_stlvnl1(&y);
            gte_stlvnl2(&z);
            out[k * 4] = (x << 3) + tx;
            out[k * 4 + 1] = (y << 3) + ty;
            out[k * 4 + 2] = (z << 3) + tz;
        }
        if (((D_800BCE54->f8 , *(s32 *)((char *)D_800BCE54 + 0xC)) & 3) != (i & 3)
            && D_800BD0B0[i + 0x12104] >= 0) {
            func_8007BE3C(D_800BD0B0[i + 0x12104], (void *)0x1F800020);
        } else {
            D_800BD0B0[i + 0x12104] =
                func_8007BC88(D_800BD0B0[i + 0x12104], (void *)0x1F800020);
        }
    }
}
