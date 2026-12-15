#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BCF90 *D_800BCF90;
Unk800BCEB0 *D_800BCEB0;

extern Unk800BD090 *D_800BD090;
void func_800829BC(s32 *, s32 *, s32);

void func_80084F6C(s32 a, s32 b)
{
    s32 lim;
    s32 k;
    s32 mode;
    s32 *p;
    s32 *q;
    s32 x, y, z;

    if (a != 0x3A) {
        if ((u32)(b - 0x19) >= 2)
            return;
        lim = 0xC00;
        k = 0x3C;
        mode = b - 0x13;
    } else {
        lim = 0x780;
        k = 0x1E;
        mode = 5;
    }
    if (D_800BD090->f6 < lim)
        return;
    p = (s32 *)&(*D_800BCE5C)->f38;
    x = p[0];
    y = p[1];
    z = p[2];
    if (func_80083F40(x >> 12, y >> 12, z >> 12) < k)
        return;
    q = (s32 *)0x1F800000;
    q[0] = (*D_800BCE5C)->f8.vx;
    q[1] = (*D_800BCE5C)->f8.vy;
    q[2] = (*D_800BCE5C)->f8.vz;
    if ((u32)(b - 0x19) >= 3) {
        q[0] -= x - (x >> 2);
        q[1] -= y - (y >> 2);
        q[2] -= z - (z >> 2);
    }
    func_800829BC(q, p, mode);
}
