/* claude-sonnet-5-5, round 2 of 5: size differs: retail 588, built 604 (143 word(s) differ word by word) */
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
} PartX;

extern char *D_800BCF90;

void func_800807A4(s32 *a0, s32 *a1, int a2)
{
    s32 x = a0[0];
    s32 y = a0[1];
    s32 z = a0[2];
    s32 *p;
    Unk800BCF90_33C0 *q;
    PartX *s;
    int i;
    int r;
    s32 vx, vy, vz;

    p = (s32 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (p) {
        p[0] = 0xEFFFF;
        p[1] = x;
        p[2] = y;
        p[3] = z;
        ((s16 *)p)[0x16 / 2] = 0;
        p[6] = 0x1000100;
    }
    q = func_8007FDB4((s32 *)(D_800BCF90 + 0x33C0), 1, 6);
    if (q) {
        r = rand();
        ((s16 *)q)[1] = (r & 3) + 9;
        ((s16 *)q)[0] = 0;
        q->f4 = x;
        q->f8 = y;
        q->fC = z;
        q->f10 = a2;
        q->f14 = 1;
        q->f16 = (r & 0x3F) + 0x190;
    }
    vx = -a1[0] >> 11;
    vy = -a1[1] >> 11;
    vz = -a1[2] >> 11;
    for (i = 0; i < 8; i++) {
        s = (PartX *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (!s)
            return;
        s->f0 = 0;
        s->f2 = i + 0x18;
        r = rand();
        s->f4 = x + (((r & 0xFF) - 0x80) << 9);
        s->f8 = y + ((((r >> 3) & 0xFF) - 0x80) << 9);
        s->fC = z + ((((r >> 6) & 0xFF) - 0x80) << 9);
        r = (r >> 8) | (r << 7);
        s->f10 = vx + (((r & 0xFF) - 0x80) << 1);
        s->f12 = vy + (((r >> 2) & 0x1FE) - 0x130);
        s->f14 = vz + ((((r >> 6) & 0xFF) - 0x80) << 1);
        if (i < 2) {
            s->f16 = 0x8B;
            s->f18 = 0x1504;
            s->f1A = (r & 0x1F) + 0xF0;
            s->f12 = s->f12 - 0x80;
        } else {
            s->f16 = 0x188;
            s->f18 = 0;
            s->f1A = i + 0x14;
        }
    }
}
