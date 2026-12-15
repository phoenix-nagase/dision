/* claude-sonnet-5-5, round 2 of 5: size differs: retail 528, built 540 (95 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} UnkEff81FDC;

extern char *D_800BCF90;

void func_80081FDC(s32 *a, s32 *b, int c) {
    s32 x = b[0], y = b[1], z = b[2];
    s32 px, py, pz;
    s32 r;
    UnkEff81FDC *p;
    px = a[0] + x + ((rand() & 0x3F) << 11);
    py = a[1] + y + ((rand() & 0x3F) << 11);
    pz = a[2] + z + ((rand() & 0x3F) << 11);
    r = rand();
    r |= rand() << 15;
    if ((c & 7) == 0) {
        p = (UnkEff81FDC *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (p) {
            p->f0 = 0xE0000;
            p->f18 = 0x100;
            p->f4 = px;
            p->f8 = py;
            p->fC = pz;
            p->f16 = 0;
            p->f1A = (r & 0x3F) + 0x3A;
        }
    }
    p = (UnkEff81FDC *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (p) {
        p->f0 = 0x100000;
        p->f18 = 0x210;
        p->f1A = (r & 0x3F) + 0x44;
        p->f4 = px;
        p->f8 = py;
        p->fC = pz;
        p->f16 = 0;
    }
    if (r & 3) {
        p = (UnkEff81FDC *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (p) {
            p->f0 = 0x180000;
            p->f10 = (x >> 9) - 0x40 + (r & 0x7F);
            p->f12 = (y >> 9) + (((r >> 3) & 0x7F) - 0x60);
            p->f14 = (z >> 9) - 0x40 + ((r >> 6) & 0x7F);
            p->f4 = px;
            p->f8 = py;
            p->fC = pz;
            if (r & 1) {
                p->f16 = 0x188;
                *(s32 *)&p->f18 = 0xE0000;
            } else {
                p->f16 = 0x8B;
                p->f18 = 0x1704;
                p->f1A = (r & 0x1F) + 0x3C;
            }
        }
    }
}
