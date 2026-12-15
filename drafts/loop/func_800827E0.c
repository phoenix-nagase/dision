/* claude-sonnet-5-5, round 1 of 4: size differs: retail 476, built 480 (61 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { char b[0x58]; } T800247AC;
extern T800247AC D_800247AC;
extern char *D_800BCF90;

void func_800827E0(s32 *a, s32 *b, u32 c) {
    T800247AC tab = D_800247AC;
    Unk800BCF90_33C0 *p;
    int s0, x, y, z;
    unsigned s2;

    if (c < 11) {
        p = func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (p != 0) {
            s0 = b[0];
            s2 = b[1];
            z = b[2];
            p->f4 = a[0] - s0 - (s0 >> 2);
            p->f8 = a[1] - s2 - ((int)s2 >> 2);
            *(s16 *)((char *)p + 0x10) = s0 >> 8;
            *(s16 *)((char *)p + 0x12) = (int)s2 >> 8;
            p->f14 = z >> 8;
            p->fC = a[2] - z - (z >> 2);
            s0 = ((int *)tab.b)[c * 2];
            s2 = ((unsigned *)tab.b)[c * 2 + 1];
            x = rand();
            p->f0 = (s0 >> 24) << 16;
            p->f16 = s2 >> 16;
            y = (unsigned)(s0 << 8) >> 24;
            *(s16 *)((char *)p + 0x18) = s2;
            *(s16 *)((char *)p + 0x1A) = s0 + (x & y);
        }
    }
}
