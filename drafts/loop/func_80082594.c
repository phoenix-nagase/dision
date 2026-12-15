/* claude-sonnet-5-5, round 1 of 4: size differs: retail 472, built 484 (90 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
} LocalPrim;

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
} LocalPrim2;

extern s32 *D_800BCF90;

void func_80082594(s32 *a0, int a1)
{
    int x, y, z, r;
    LocalPrim *p;
    LocalPrim2 *q;

    x = a0[0] + ((rand() & 0x3F) - 0x20 << 12);
    y = a0[1] + ((rand() & 0x3F) - 0x20 << 12);
    z = a0[2] + ((rand() & 0x3F) - 0x20 << 12);
    r = rand();
    if (a1 & 1) {
        p = (LocalPrim *)func_8007FDB4((s32 *)((char *)D_800BCF90 + 0x600), 3, 7);
        if (p) {
            p->f0 = 0x820000;
            p->h10 = r & 0x3F;
            p->h12 = -0x70;
            p->h14 = (r >> 6) & 0x3F;
            p->h16 = 0x80;
            p->h18 = 0x210;
            p->f4 = x;
            p->f8 = y;
            p->fC = z;
            p->h1A = ((r >> 3) & 0x3F) + 0x4E;
        }
    } else {
        p = (LocalPrim *)func_8007FDB4((s32 *)((char *)D_800BCF90 + 0x600), 3, 7);
        if (p) {
            p->f0 = 0xAFFFC;
            p->h18 = 0x100;
            p->f4 = x;
            p->f8 = y;
            p->fC = z;
            p->h16 = 0;
            p->h1A = (r & 0x3F) + 0x30;
        }
    }
    if ((a1 & 1) && (r & 1)) {
        q = (LocalPrim2 *)func_8007FDB4((s32 *)((char *)D_800BCF90 + 0x1098), 10, 7);
        if (q) {
            q->f0 = 10;
            q->f2 = (r & 0x1F) + 0x28;
            q->h10 = r & 0x3F;
            q->h12 = -0x70;
            q->h14 = (r >> 6) & 0x3F;
            q->h16 = 0x80;
            q->h18 = 0x1604;
            q->f4 = x;
            q->f8 = y;
            q->fC = z;
            q->h1A = ((r >> 3) & 0x3F) + 0x64;
        }
    }
}
