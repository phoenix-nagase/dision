/* claude-sonnet-5-5, round 3 of 6: 91 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void *func_80059E1C(u8 *obj, u8 *prim, u8 *ot)
{
    int t = obj[0x9F];
    u8 *e = obj + (obj[0x10] * 7 + t * 35) * 2;
    int d = *(short *)(e + 0x1C);
    short w = 256 / d;
    short h = 280 / d;
    int tpage = 0;
    int clut = 0;
    unsigned char x, y;
    u32 *p = (u32 *)prim;
    int c = 100;
    short b = 0x20;
    short w2 = 0x100;
    int h2 = 0x118;
    u32 m = 0xFFFFFF;

    x = e[0x18] - w / 2;
    y = e[0x1A] - h / 2;
    switch (t) {
    case 0:
        clut = 0x8C;
        tpage = 0x4630;
        break;
    case 1:
        clut = 0x8E;
        tpage = 0x46B0;
        break;
    }
    p[1] = 0x808080;
    p[2] = (c << 16) | b;
    p[3] = (tpage << 16) | (y << 8) | x;
    p[4] = (c << 16) | (b + w2);
    p[5] = (clut << 16) | (y << 8) | (x + w - 1);
    p[6] = ((h2 | c) << 16) | b;
    p[7] = ((y + h - 1) << 8) | x;
    p[8] = ((h2 | c) << 16) | (b + w2);
    p[9] = ((y + h - 1) << 8) | (x + w - 1);
    prim[3] = 9;
    prim[7] = 0x2C;
    *(u32 *)prim = (*(u32 *)prim & 0xFF000000) | (*(u32 *)(ot + 0xC) & m);
    *(u32 *)(ot + 0xC) = (*(u32 *)(ot + 0xC) & 0xFF000000) | ((u32)prim & m);
    return prim + 0x28;
}
