/* claude-sonnet-5-5, round 1 of 4: size differs: retail 508, built 516 (123 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    short f0;
    short f2;
    int f4;
    int f8;
    int fC;
    short f10;
    short f12;
    short f14;
    short f16;
    short f18;
    short f1A;
} PartX;

extern char *D_800BCF90;

void func_80083844(int *p, int b)
{
    int x = p[0];
    int y = p[1];
    int z = p[2];
    PartX *q;
    int r, t;

    q = (PartX *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
    if (q) {
        r = rand();
        t = (r >> 8) | (r << 7);
        q->f0 = 10;
        q->f10 = (t + 0x14) & 0x7F;
        q->f14 = ((t >> 6) + 0x32) & 0x7F;
        q->f12 = -0x190;
        q->f16 = 0x87;
        q->f18 = 0x1A04;
        q->f2 = (r & 0xF) + 0x28;
        q->f4 = x + (((r & 0xFF) - 0x80) << 10);
        q->f8 = y + ((((r >> 3) & 0xFF) - 0x80) << 10);
        q->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 10);
        q->f1A = (t & 0x7F) + 0x1F4;
    }
    if (b) {
        q = (PartX *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (q) {
            r = rand();
            q->f0 = 10;
            q->f2 = (r & 0xF) + 0x64;
            q->f4 = x + (((r & 0xFF) - 0x80) << 11);
            q->f8 = y + ((((r >> 3) & 0xFF) - 0x80) << 11);
            q->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 11);
            r = rand();
            q->f10 = (r & 0x7F) + 0x14;
            q->f14 = ((r >> 7) & 0x7F) + 0x32;
            q->f12 = -0x190 - (r & 0xF);
            q->f16 = 0x80;
            q->f18 = 0x210;
            q->f1A = ((r >> 4) & 0x7F) + 0x1F4;
        }
    }
}
