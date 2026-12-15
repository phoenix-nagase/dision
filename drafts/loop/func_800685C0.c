/* claude-sonnet-5-5, round 4 of 7: 22 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

char *D_800BD080;

Unk800BD080_C8 *func_800685C0(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    s32 flags = *(s32 *)(D_800BD080 + 0x1548);
    s32 i;
    s32 one;
    Unk800BD080_C8 *r;
    s32 a2v, a3v;
    s32 v;

    if (flags == -1) return 0;
    i = 0;
    if (flags & 1) {
        do {
            i++;
        } while (flags & (1 << i));
    }
    one = 1;
    flags |= one << i;
    *(s32 *)(D_800BD080 + 0x1548) = flags;
    D_800BD080[0x48 + (arg0 & 0x3F)]++;
    r = (Unk800BD080_C8 *)(D_800BD080 + 0xC8 + i * 0x94);
    r->f4 = 0;
    r->f8 = 0;
    r->fA = 0;
    r->f0 = 0;
    r->f34 = 1;
    r->f35 = 0;
    r->f1A = 0x40;
    r->f6C = arg0;
    r->f1C = ((s32 *)arg1)[0];
    r->f20 = ((s32 *)arg1)[1];
    r->f24 = ((s32 *)arg1)[2];
    r->f2C = ((s16 *)arg1)[8];
    r->f2E = ((s16 *)arg1)[9];
    r->f30 = ((s16 *)arg1)[10];
    r->f38 = ((s32 *)arg2)[0];
    r->f3C = ((s32 *)arg2)[1];
    r->f40 = ((s32 *)arg2)[2];
    v = func_80083F40(r->f38 >> 12, r->f3C >> 12, r->f40 >> 12);
    r->f64 = v << 12;
    r->f50 = v << 12;
    r->f60 = 0;
    r->f48 = 0;
    r->f4C = 0;
    r->f58 = 0;
    r->f5A = 0;
    r->f5C = 0;
    r->f68 = 0x1D4C0;
    r->f70 = arg3;
    if (arg3 != -1) {
        s32 a1 = arg3 & 0x3F;
        Unk800BCE4C *a0 = D_800BCE5C[a1];
        D_800BD080[0x88 + a1]++;
        a3v = (s32)&a0->f8;
        D_800BD080[8 + a1] = i;
        a2v = (s32)&a0->f38;
        if (arg3 & 0x20) {
            *(s32 *)(D_800BD080 + 4) |= one << (arg3 & 0x1F);
        } else {
            *(s32 *)D_800BD080 |= one << a1;
        }
    } else {
        a2v = (s32)&r->f1C;
        a3v = a2v;
        r->f0 |= 1;
    }
    *(s32 *)((char *)r + 0x74) = a3v;
    *(s32 *)((char *)r + 0x78) = a2v;
    return r;
}
