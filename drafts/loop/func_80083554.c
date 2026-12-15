/* claude-sonnet-5-5, round 2 of 5: size differs: retail 528, built 540 (128 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} UnkEff83554;

void func_80083554(s32 *a0, int a1)
{
    UnkEff83554 *p;
    s32 x = a0[0];
    s32 y = a0[1];
    s32 z = a0[2];
    s32 base = y + (s32)0xFFBE6000;
    s32 q;
    s32 i;
    s32 vx;
    s32 vy;
    int r;
    int t;

    p = (UnkEff83554 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
    if (p) {
        r = rand();
        p->f0 = 10;
        p->f2 = (r & 0xF) + 0x28;
        p->f10 = r & 0x3F;
        p->f12 = -0x160;
        p->f14 = (r >> 6) & 0x3F;
        p->f16 = 0x85;
        p->f4 = x;
        p->f8 = base;
        p->fC = z;
        p->f18 = 0x1804;
        p->f1A = (r & 0x7F) + 0xC8;
    }
    q = base;
    if (a1) {
        vx = -0x140;
        vy = 0xC8;
        i = 0;
        do {
            p = (UnkEff83554 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
            if (!p)
                break;
            r = rand();
            t = (r >> 8) | (r << 7);
            p->f4 = x + (((r & 0xFF) - 0x80) << 8);
            p->f8 = q + ((((r >> 3) & 0xFF) - 0x80) << 8);
            p->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 8);
            q -= 0x50000;
            p->f12 = (vx - 0x80) + ((t >> 3) & 0xFF);
            vx = vx - 0x60 - (t & 0xF);
            p->f1A = vy + (t & 0x3F);
            vy = vy + 0x46 + (t & 7);
            p->f2 = i * 4 + (r & 3) + 0x10;
            i++;
            p->f0 = -1;
            p->f10 = (t & 0xFF) - 0x80;
            p->f14 = ((t >> 6) & 0xFF) - 0x80;
            p->f16 = 0x85;
            p->f18 = 0x100;
        } while (i < 5);
    }
}
