/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: size differs: retail 532, built 528 (131 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

typedef struct {
    volatile u32 flags;
    u32 field4;
    u16 field8;
    u16 fieldA;
    u16 fieldC;
    u16 fieldE;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 pad[5];
    u8 data18[0x14];
    u8 data2C[4];
} S1_80025BC8;

typedef struct {
    u8 *field0;
    u8 *field4;
    u8 pad[0x1014 - 8];
    u8 *field1014;
    u8 *field1018;
} S2_80025BC8;

extern S1_80025BC8 *D_800BCE48;
extern S2_80025BC8 *D_800BCE58;
extern u8 D_800BD0D0[];

void func_80025BC8(void) {
    S1_80025BC8 *p;
    S2_80025BC8 *q;
    u8 *base;
    u32 flags;
    u8 b0, b1, b2;

    p = D_800BCE48;
    flags = p->flags;
    if (flags == 0) return;
    base = D_800BD0D0;
    q = D_800BCE58;

    if (flags & 0x40) {
        if (p->field4 == 0) {
            q->field4 = base + 0x114;
            q->field1018 = base + 0x128;
        } else {
            p->flags = flags & ~0x40;
            if (p->field4 == 1) {
                q->field4 = base + 0x13C;
                q->field1018 = base + 0x13C;
            }
        }
        flags = p->flags;
    }

    if (flags & 1) {
        if (p->field4 == 0) {
            q->field0 = base;
            q->field1014 = base + 0x5C;
        } else {
            p->flags = (flags & ~1) | 0x40;
            if (p->field4 == 1) {
                q->field0 = base + 0xB8;
                q->field1014 = base + 0xB8;
            }
        }
    }
    flags = p->flags;

    if (flags & 0x10) {
        p->flags = flags & ~0x10;
        q->field4 = p->data18;
        q->field1018 = p->data18;
        p->flags |= 1;
        flags = p->flags;
    }

    if (flags & 0x20) {
        p->flags = flags & ~0x20;
        q->field0 = p->data2C;
        q->field1014 = p->data2C;
        p->flags |= 1;
    }
    flags = p->flags;

    if (flags & 2) {
        p->flags = flags & ~2;
        *(u16 *)(base + 0x11C) = p->field8;
        *(u16 *)(base + 0x11E) = p->fieldC;
        *(u16 *)(base + 0x130) = p->field8;
        *(u16 *)(base + 0x132) = p->fieldC;
        *(u16 *)(base + 0x144) = p->field8;
        *(u16 *)(base + 0x146) = p->fieldC;
    }
    flags = p->flags;

    if (flags & 4) {
        p->flags = flags & ~4;
        base[0xD0] = 0;
        base[0x74] = 0;
        base[0x18] = 0;
        flags = p->flags;
    }

    if (flags & 8) {
        p->flags = flags & ~8;
        b0 = p->field10;
        b1 = p->field11;
        b2 = p->field12;
        base[0xD0] = 1;
        base[0x74] = 1;
        base[0x18] = 1;
        base[0x19] = b0;
        base[0x1A] = b1;
        base[0x1B] = b2;
        base[0x75] = b0;
        base[0x76] = b1;
        base[0x77] = b2;
        base[0xD1] = b0;
        base[0xD2] = b1;
        base[0xD3] = b2;
    }
}
