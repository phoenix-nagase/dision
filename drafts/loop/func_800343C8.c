/* claude-sonnet-5-5, round 2 of 5: size differs: retail 760, built 748 (188 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

#define LINK(q) \
    *(u32 *)(q) = *(u32 *)ot | 0x3000000; \
    *(u32 *)ot = ((u32)(q) << 8) >> 8

u32 *func_800343C8(u32 *ot, u32 *p, short *r, int mode)
{
    int x = r[0];
    int y = r[1];
    int w = r[2];
    int h = r[3];
    u32 hi, c, t, s;
    int hs;
    u32 *q;

    if (mode == 1) {
        hs = 0x5DD6;
        c = 0x76808080;
        t = 0x62000000;
        s = 0x62484848;
    } else if (mode == 2) {
        hs = 0x5D56;
        c = 0x76808080;
        t = 0x62000098;
        s = 0x620030F8;
    } else {
        hs = 0x5D56;
        c = 0x74808080;
        t = 0x60000098;
        s = 0x600030F8;
    }
    hi = hs << 16;

    q = p;
    q[1] = c; ((short *)q)[4] = x; ((short *)q)[5] = y; q[3] = hi | 0x40E8;
    LINK(q);
    q = p + 4;
    q[1] = c; ((short *)q)[4] = x + w - 8; ((short *)q)[5] = y; q[3] = hi | 0x40F8;
    LINK(q);
    q = p + 8;
    q[1] = c; ((short *)q)[4] = x; ((short *)q)[5] = y + h - 8; q[3] = hi | 0x50E8;
    LINK(q);
    q = p + 12;
    q[1] = c; ((short *)q)[4] = x + w - 8; ((short *)q)[5] = y + h - 8; q[3] = hi | 0x50F8;
    LINK(q);
    q = p + 16;
    q[1] = t; ((short *)q)[4] = x; ((short *)q)[5] = y + 8; ((short *)q)[6] = 2; ((short *)q)[7] = h - 16;
    LINK(q);
    q = p + 20;
    q[1] = t; ((short *)q)[4] = x + w - 2; ((short *)q)[5] = y + 8; ((short *)q)[6] = 2; ((short *)q)[7] = h - 16;
    LINK(q);
    q = p + 24;
    q[1] = t; ((short *)q)[4] = x + 8; ((short *)q)[5] = y; ((short *)q)[6] = w - 16; ((short *)q)[7] = 2;
    LINK(q);
    q = p + 28;
    q[1] = t; ((short *)q)[4] = x + 8; ((short *)q)[5] = y + h - 2; ((short *)q)[6] = w - 16; ((short *)q)[7] = 2;
    LINK(q);
    q = p + 32;
    q[1] = s; ((short *)q)[4] = x + 8; ((short *)q)[5] = y + 2; ((short *)q)[6] = w - 16; ((short *)q)[7] = 6;
    LINK(q);
    q = p + 36;
    q[1] = s; ((short *)q)[4] = x + 2; ((short *)q)[5] = y + 8; ((short *)q)[6] = w - 4; ((short *)q)[7] = h - 16;
    LINK(q);
    q = p + 40;
    q[1] = s; ((short *)q)[4] = x + 8; ((short *)q)[5] = y + h - 8; ((short *)q)[6] = w - 16; ((short *)q)[7] = 6;
    LINK(q);
    return p + 44;
}
