/* claude-sonnet-5-5, round 1 of 4: size differs: retail 648, built 664 (148 word(s) differ word by word) */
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
} P;

extern char *D_800BCF90;

void func_80089504(int a, int b, int c)
{
    int i;
    int s2;
    int r;
    int t;
    P *p;

    i = 0;
    do {
        p = (P *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (p == 0)
            break;
        r = rand();
        t = (r << 8) | (r >> 7);
        p->f4 = a + (((r & 0xFF) - 0x80) << 11);
        p->f0 = ~i;
        i++;
        p->f10 = ((t & 0xFF) - 0x80) << 1;
        p->f8 = b + ((((r >> 3) & 0xFF) - 0x80) << 11);
        p->f12 = (((t >> 3) & 0xFF) - 0x80) << 1;
        p->f14 = (((t >> 6) & 0xFF) - 0x80) << 1;
        p->f16 = 0x85;
        p->f18 = 0x100;
        p->f2 = (r & 7) + 0x18;
        p->f1A = (t & 0xFF) + 0x12C;
        p->fC = c + ((((r >> 6) & 0xFF) - 0x80) << 11);
    } while (i < 6);

    p = (P *)func_8007FDB4((s32 *)(D_800BCF90 + 0x33C0), 1, 6);
    i = 0;
    if (p) {
        r = rand();
        p->f0 = 0;
        p->f2 = (r & 3) + 0x14;
        p->f4 = a;
        p->f8 = b;
        p->fC = c;
        p->f14 = 0;
        p->f16 = (r & 0xFF) + 0x640;
    }
    s2 = 0x244;
    do {
        p = (P *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (p == 0)
            break;
        p->f0 = 0;
        p->f2 = i + 0x32;
        r = rand();
        t = (r << 7) | (r >> 8);
        p->f10 = (t & 0xFF) - 0x80;
        p->f12 = ((t >> 3) & 0xFF) - 0x80;
        p->f14 = ((t >> 6) & 0xFF) - 0x80;
        p->f4 = a + (((r & 0xFF) - 0x80) << 11);
        p->f8 = b + ((((r >> 3) & 0xFF) - 0x80) << 11);
        p->fC = c + ((((r >> 6) & 0xFF) - 0x80) << 11);
        if (i & 1) {
            p->f16 = 0x87;
            p->f18 = 0x1804;
            p->f1A = s2;
        } else {
            p->f16 = 0x180;
            p->f18 = 0;
            p->f1A = i + 0x1E;
        }
        i++;
        s2 += 0x20;
    } while (i < 24);
}
