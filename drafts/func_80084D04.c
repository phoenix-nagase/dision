#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BCF90 *D_800BCF90;
Unk800BCEB0 *D_800BCEB0;

void func_80084D04(void *p, s32 n)
{
    s32 *a0 = p;
    Unk800BCF90_1098 *base;
    Unk800BCF90_1098 *e;
    s32 *q;
    u32 m;
    s32 k;
    s32 j;
    s32 c;
    s32 vx, vy, vz;
    s32 f;
    s32 s;
    s32 off;

    base = (Unk800BCF90_1098 *)(a0 + n);
    off = 0;
    for (k = 0; k < n; a0++, k++, off += 0x380) {
        m = *a0;
        if (m == 0)
            continue;
        e = (Unk800BCF90_1098 *)((char *)base + off);
        q = a0;
        for (j = 0; m != 0; j++, e++, m >>= 1) {
            if (!(m & 1))
                continue;
            c = (u16)e->f0 + 1;
            e->f0 = c;
            if (((c << 16) >> 16) >= e->f2) {
                *q &= ~(1 << j);
                continue;
            }
            f = (u16)e->f16;
            if ((f & 0xFF) == 0)
                continue;
            vx = e->f10;
            vy = e->f12;
            vz = e->f14;
            vx <<= 8;
            vy <<= 8;
            vz <<= 8;
            e->f4 += vx;
            e->fC += vz;
            e->f8 += vy;
            if ((f & 0x1F) == 0)
                continue;
            s = f & 7;
            if (s != 0) {
                vx -= vx >> s;
                vy -= vy >> s;
                vz -= vz >> s;
            }
            s = f & 0x18;
            if (s != 0) {
                if (s == 8)
                    vy += 0x8AA;
                else if (s == 0x10)
                    vy += 0x1A00;
                else
                    vy += 0x3400;
            }
            e->f10 = vx >> 8;
            e->f12 = vy >> 8;
            e->f14 = vz >> 8;
        }
    }
}
