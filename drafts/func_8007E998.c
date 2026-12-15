#include "common.h"
#include "ace3/structs.h"
/* The record func_8007E998 acts on (to go in structs.h once it matches). */
typedef union {
    struct { u32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } w;
    struct { u16 f0; s16 f2; s16 f4; s16 f6; } h;
} Unk8007E998;
extern void func_8006C760(int idx, Unk8007A260_A0 *a, s32 *b, int c);
extern void func_8006C99C(int idx);
extern void func_8006C6B8(int idx, int val, Unk8007A260_A0 *a);
extern void func_8006C740(int idx);
void func_8007E998(Unk8007E998 *p)
{
    Unk8007A260_A0 a;
    s32 b[3];
    s32 x, y, z;
    int k, mx, my, mz;
    Unk8007A260_A0 c;
    k = (p->w.f0 >> 7) & 3;
    switch (k) {
    case 0:
        b[0] = p->h.f2 << 6;
        b[1] = p->h.f4 << 6;
        b[2] = p->h.f6 << 6;
        x = p->w.f8;
        y = p->w.fC;
        z = p->w.f10;
        mx = (x >> 12) << 12;
        my = (y >> 12) << 12;
        mz = (z >> 12) << 12;
        x = (x << 20) >> 18;
        y = (y << 20) >> 18;
        z = (z << 20) >> 18;
        a.f0[0] = mx;
        a.f0[1] = my;
        a.f0[2] = mz;
        a.f10 = x;
        a.f12 = y;
        a.f14 = z;
        func_8006C760((p->w.f0 >> 9) & 0x7F, &a, b, p->w.f14);
        break;
    case 1:
        func_8006C99C((p->w.f0 >> 9) & 0x7F);
        break;
    case 2:
        x = p->w.f4;
        y = p->w.f8;
        z = p->w.fC;
        mx = (x >> 12) << 12;
        my = (y >> 12) << 12;
        mz = (z >> 12) << 12;
        x = (x << 20) >> 18;
        y = (y << 20) >> 18;
        z = (z << 20) >> 18;
        c.f0[0] = mx;
        c.f0[1] = my;
        c.f0[2] = mz;
        c.f10 = x;
        c.f12 = y;
        c.f14 = z;
        func_8006C6B8((p->w.f0 >> 9) & 0x7F, (u16)p->h.f2, &c);
        break;
    case 3:
        func_8006C740((p->w.f0 >> 9) & 0x7F);
        break;
    }
}
