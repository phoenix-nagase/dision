/* claude-sonnet-5-5, round 2 of 2: size differs: retail 284, built 288 (67 word(s) differ word by word) */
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
} Local33C0;

extern char *D_800BCF90;

void func_80082C1C(void *a0, void *a1)
{
    s32 *p = a0;
    s32 *q = a1;
    Local33C0 *r;
    int x, y, z;
    int v;

    r = (Local33C0 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (r != 0) {
        x = q[0];
        y = q[1];
        z = q[2];
        r->f4 = p[0] - x;
        r->f8 = p[1] - y;
        r->f16 = 0x87;
        r->fC = p[2] - z;
        v = rand();
        r->f0 = (v & 1) + 4;
        r->f2 = (v & 3) + 0x28;
        x = ((-x) >> 6) - 0x40 + (v & 0x7F);
        y = ((-y) >> 6) - 0x40 + ((v >> 3) & 0x7F);
        z = ((-z) >> 6) - 0x40 + ((v >> 6) & 0x7F);
        r->f10 = x;
        r->f12 = y;
        r->f14 = z;
        r->f18 = 0x111;
        r->f1A = (v & 0x3F) + 0xF0;
    }
}
