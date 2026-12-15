/* claude-sonnet-5-5, round 1 of 4: size differs: retail 488, built 504 (114 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u16 D_800BCDEC[], D_800BCDDC[], D_800BCDE4[];
extern u16 D_800BCE04[], D_800BCDF4[], D_800BCDFC[];

Unk800BD080_C8 *func_80068800(s32 arg0, void *arg1, void *arg2, s32 arg3, u32 flags) {
    Unk800BD080_C8 *p;
    u32 a, b, c;

    p = func_800685C0(arg0, arg1, arg2, arg3);
    if (p == 0) {
        return 0;
    }
    if (!(flags & 0x1000000)) {
        p->f35 |= 8;
    }
    if (flags & 0x2000000) {
        p->f35 |= 0x20;
    } else {
        p->f35 |= 0x10;
    }
    if (flags & 0x4000000) {
        p->f0 |= 0x80;
    }
    if (flags & 0x8000000) {
        p->f0 |= 0x100;
    }
    p->f0 |= 8;
    p->f6 = 0;
    p->f7 = 0;
    a = flags & 0xFF;
    b = (flags >> 8) & 0xFF;
    c = (flags >> 16) & 0xFF;
    if (a == 2) {
        a = !(func_80083DFC(arg1, *(void **)((char *)p + 0x74)) < 0x1388);
    }
    if (a == 0) {
        p->f5 = 0;
        p->f18 = D_800BCDEC[b];
        p->f7C = D_800BCDDC[c];
        p->f80 = 0x50000;
        p->f84 = 0x1E00;
        p->f88 = 0xE00;
        p->f7E = D_800BCDE4[c];
    } else if (a == 1) {
        p->f5 = a;
        p->f18 = D_800BCE04[b];
        p->f7C = D_800BCDF4[c];
        p->f7E = D_800BCDFC[c];
        p->f80 = 0x78000;
        p->f84 = 0x1400;
        p->f88 = 0x1400;
    } else {
        return 0;
    }
    return p;
}
