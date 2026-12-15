/* claude-sonnet-5-5, round 1 of 4: 180 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s32 *D_800BCFB0;

void func_8003DA08(void)
{
    int i;
    Unk800C6A60 *p = (Unk800C6A60 *)((char *)D_800C6A60 + 0x18);
    Unk800C6ED0 **q = D_800C6ED0 + 2;
    s32 *w = D_800C6FD0 + 2;
    int t2 = D_800C6D60.f1C;
    Unk800BCE4C *pl = D_800BCE5C[0];
    int big = t2 > 0x7FFF;

    for (i = 2; i < 0x40; i++, q++, w++, p = (Unk800C6A60 *)((char *)p + 0xC)) {
        Unk800BCE4C *e = D_800BCE5C[i];
        s32 *c;
        int dx, dz, a, b, d;
        s32 *r;
        p->f0 &= 0xF0;
        if ((e->f0 & 0x4000) != 0x4000) continue;
        if ((*w & 1) != 1) continue;
        if (!(*w & 0x2000)) continue;
        if (p->f8 > t2) continue;
        c = D_800BCFB0;
        dx = (e->f8.vx >> 12) - c[0];
        dz = c[1] - (e->f8.vz >> 12);
        a = ((dx * c[3] + dz * c[2]) >> 12) << 5;
        b = (((-dx) * c[2] + dz * c[3]) >> 12) << 5;
        a /= t2;
        b /= t2;
        if ((unsigned)(a + 0x1F) < 0x3F && (unsigned)(b + 0x1F) < 0x3F) {
            u8 f = p->f0;
            ((u8 *)p)[6] = a + 0x2C;
            ((u8 *)p)[7] = b + 0x2E;
            p->f0 = f | 1;
            if (big) p->f0 = f | 9;
            if (((u8 *)&D_800C6D60)[0xE] == 2) p->f0 |= 4;
            d = (pl->f8.vy - e->f8.vy) >> 12;
            if (d > 0x1000) p->f1 = 2;
            else if (d < -0x1000) p->f1 = 1;
            else p->f1 = 0;
            ((u8 *)p)[4] = ((e->f18.vy - pl->f18.vy + 0x200) & 0x3FFF) >> 10;
            if (p->f0 & 0x10) {
                s32 *o = (s32 *)*q;
                if (o) {
                    int v = 0x83;
                    if (!(o[0] & 2) && !(o[8] & 0x20000)) {
                        v = 0x83 - ((o[1] - 0x8000) >> 6);
                        if (v > 0x83) v = 0x83;
                        if (v < 0x13) v = 0x13;
                    }
                    p->f2 = 0;
                    ((u8 *)p)[3] = v;
                }
            }
        }
    }
}
