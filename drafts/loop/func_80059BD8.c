/* claude-sonnet-5-5, round 3 of 6: 91 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

u8 *func_80059BD8(u8 *o, u32 *p, u32 *ot)
{
    int delta = 0;
    int base = 0;
    u16 *q;
    short t2, a1;
    int d, v, m;
    short s;

    q = (u16 *)(o + (o[0x10] * 7 + o[0x9F] * 37) * 2);
    t2 = q[0x14 / 2] + q[0x18 / 2];
    a1 = q[0x1A / 2];
    if (a1 == 0)
        a1 = q[0x16 / 2];
    d = a1 - t2;

    switch (o[0xA]) {
    case 3:
    case 5:
        delta = -255;
        base = 255;
        break;
    case 2:
    case 4:
        delta = 255;
        base = 0;
        break;
    }

    if (*(int *)(o + 4) < t2)
        d = base;
    else
        d = base + (*(int *)(o + 0xC) * (short)delta) / d;

    s = d;
    v = 255;
    if (s < 256) {
        if (s >= 0)
            v = d;
        else
            v = 0;
    }
    delta = 0;
    v &= 0xFF;
    p[1] = 0x62000000 | (v << 16) | (v << 8) | v;
    p[2] = 0x640020;
    p[3] = 0x1180100;
    p[0] = ot[1] | 0x03000000;
    ot[1] = (u32)p & 0xFFFFFF;

    m = o[0xA];
    p += 4;
    if (m >= 2) {
        if (m < 4)
            delta = 0x20;
        else if (m < 6)
            delta = 0x40;
    }
    ((u8 *)p)[3] = 1;
    p[1] = delta | 0xE1000200;
    p[0] = (p[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
    ot[1] = (ot[1] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return (u8 *)(p + 2);
}
