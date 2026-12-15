#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

Unk800BCBB4 *D_800BCBB4;
Unk800BCBB0 *D_800BCBB0;

s32 func_8002B9EC(u_int **a0, Unk8002B9EC **a1)
{
    Unk8002B9EC *e;
    s32 v, i, w0, w4;
    u32 n;
    s32 m;
    s32 *src;
    s32 *dst;

    if (D_800BCBAC->f20 != 0x40 || D_800BCBB4->f34 <= 0) {
        s32 k = D_800BCBAC->f1D;
        if (D_800BCBAC->f0 & 0x8000) {
            D_800BCBB0->f0 &= ~(1 << k);
        }
        return 1;
    }
    e = (Unk8002B9EC *)D_800BCBB4->f3C;
    v = e->f0;
    if (v == 4) {
        e->f0 = 0;
        D_800BCBB4->f3C = D_800BCBB4->f10;
        D_800BCBB4->f38 = 0;
        D_800BCBB4->f40 = D_800BCBB4->f14;
        e = (Unk8002B9EC *)D_800BCBB4->f3C;
        v = e->f0;
    }
    if (v != 2) {
        return 1;
    }
    if (D_800BCBAC->f0 & 0x8000) {
        src = (s32 *)((char *)e + 0x10);
        n = 0;
        i = D_800BCBAC->f1D;
        dst = &D_800BCBB0->f4[i * 4];
        D_800BCBB0->f0 |= 1 << i;
        for (; n < 4; n++) {
            *dst++ = *src++;
        }
    }
    *(s32 *)a1 = D_800BCBB4->f3C;
    *(s32 *)a0 = D_800BCBB4->f40;
    w4 = D_800BCBB4->f4;
    w0 = D_800BCBB4->f0;
    D_800BCBB4->f38 += e->f2;
    if (D_800BCBB4->f38 >= D_800BCBB4->fC) {
        D_800BCBB4->f38 = 0;
        D_800BCBB4->f3C = D_800BCBB4->f10;
        D_800BCBB4->f40 = D_800BCBB4->f14;
    } else if (e->f2 != 0) {
        m = 0;
        do {
            D_800BCBB4->f3C += w0 << 2;
            D_800BCBB4->f40 += w4 << 2;
            m++;
        } while (m < e->f2);
    }
    D_800BCBB4->f34--;
    return 0;
}
