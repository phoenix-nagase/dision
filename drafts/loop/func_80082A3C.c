/* claude-sonnet-5-5, round 2 of 2: size differs: retail 280, built 284 (65 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BCF90;

void func_80082A3C(s32 *a, s32 *b)
{
    Unk800BCF90_33C0 *p;
    s16 *h;
    int r;
    int b0, b1, b2;

    p = func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
    if (p != 0) {
        h = (s16 *)p;
        r = rand();
        p->f0 = ((r & 3) + 9) << 16;
        h[12] = 0x1C04;
        h[13] = (r & 0x3F) + 0x32;
        r = rand();
        b0 = b[0];
        b1 = b[1];
        b2 = b[2];
        p->f4 = a[0] + b0 + (((r & 0xFF) - 0x80) << 8);
        p->f8 = a[1] + b1 + ((((r >> 3) & 0xFF) - 0x80) << 8);
        h[10] = b2 >> 10;
        h[11] = 0x8A;
        h[8] = b0 >> 10;
        h[9] = (b1 >> 10) - 0x90;
        p->fC = a[2] + b2 + ((((r >> 6) & 0xFF) - 0x80) << 8);
    }
}
