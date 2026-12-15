/* claude-sonnet-5-5, round 1 of 4: size differs: retail 508, built 516 (123 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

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
} LocalP;

extern int D_800BCF90;

void func_80083A40(int *p, int flag)
{
    int x = p[0];
    int y = p[1];
    int z = p[2];
    LocalP *e;
    int r;

    e = (LocalP *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
    if (e != 0) {
        r = rand();
        e->f0 = 10;
        e->f2 = (r & 7) + 0x1E;
        e->f4 = x + (((r & 0xFF) - 0x80) << 10);
        e->f8 = y + ((((r >> 3) & 0xFF) - 0x80) << 10);
        e->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 10);
        r = (r >> 8) | (r << 7);
        e->f10 = (r + 0x14) & 0x7F;
        e->f14 = ((r >> 6) + 0x32) & 0x7F;
        e->f12 = -0x190;
        e->f16 = 0x87;
        e->f18 = 0x1904;
        e->f1A = (r & 0x7F) + 0x190;
    }
    if (flag) {
        e = (LocalP *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (e != 0) {
            r = rand();
            e->f0 = 8;
            e->f2 = (r & 7) + 0x44;
            e->f4 = x + (((r & 0xFF) - 0x80) << 10);
            e->f8 = y + ((((r >> 3) & 0xFF) - 0x80) << 10);
            e->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 10);
            r = rand();
            e->f10 = (r & 0x7F) + 0x14;
            e->f14 = ((r >> 7) & 0x7F) + 0x32;
            e->f12 = -0x190 - (r & 0x1F);
            e->f16 = 0x80;
            e->f18 = 0x210;
            e->f1A = ((r >> 4) & 0x7F) + 0x190;
        }
    }
}
