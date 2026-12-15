/* claude-sonnet-5-5, round 2 of 5: size differs: retail 712, built 760 (160 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct { s32 pad0; s32 pad4; s32 pad8; s32 cnt; } PrimHdr;
extern PrimHdr *D_800BCFB8;
extern char *D_800BCFBC;
extern Unk800C67A0 *D_800C67A0[0x40];

typedef struct { s32 f0; s32 f4; s16 h[6]; } PQ;

int func_8003FA80(int idx, unsigned flags)
{
    int v[4];
    Unk800C67A0 *a;
    Unk800C6ED0 *b;
    PrimHdr *h;
    PQ *p;
    int d;
    short t;

    flags |= 0x4A000000;
    a = D_800C67A0[idx];
    if (a == 0 || (b = D_800C6ED0[idx]) == 0) return 1;
    t = a->f6;
    v[0] = a->f8 - a->f6;
    v[1] = a->f8 + a->f6;
    v[2] = a->fA - a->f6;
    v[3] = a->fA + a->f6;
    if (b->f0 & 0x100) {
        h = D_800BCFB8;
        p = (PQ *)(D_800BCFBC + h->cnt * 24 + 0x408);
        p->f4 = flags;
        p->h[2] = p->h[0] = v[0];
        p->h[4] = v[1];
        p->h[1] = v[3];
        p->h[5] = p->h[3] = v[2];
        h->cnt++;
        p = (PQ *)((char *)p + 0x18);
        p->f4 = flags;
        p->h[2] = p->h[0] = v[1];
        p->h[4] = v[0];
        p->h[1] = v[2];
        p->h[5] = p->h[3] = v[3];
    } else {
        d = (t << 16) >> 18;
        h = D_800BCFB8;
        p = (PQ *)(D_800BCFBC + h->cnt * 24 + 0x408);
        p->f4 = flags;
        p->h[4] = p->h[2] = v[0];
        p->h[0] = v[0] + d;
        p->h[5] = p->h[3] = p->h[1] = v[2];
        p->h[5] = v[2] + d;
        h->cnt++;
        p = (PQ *)((char *)p + 0x18);
        p->f4 = flags;
        p->h[4] = p->h[2] = v[1];
        p->h[0] = v[1] - d;
        p->h[5] = p->h[3] = p->h[1] = v[2];
        p->h[5] = v[2] + d;
        h->cnt++;
        p = (PQ *)((char *)p + 0x18);
        p->f4 = flags;
        p->h[4] = p->h[2] = v[0];
        p->h[0] = v[0] + d;
        p->h[5] = p->h[3] = p->h[1] = v[3];
        p->h[5] = v[3] - d;
        h->cnt++;
        p = (PQ *)((char *)p + 0x18);
        p->f4 = flags;
        p->h[4] = p->h[2] = v[1];
        p->h[0] = v[1] - d;
        p->h[5] = p->h[3] = p->h[1] = v[3];
        p->h[5] = v[3] - d;
    }
    h->cnt++;
}
