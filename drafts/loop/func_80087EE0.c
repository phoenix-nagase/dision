/* claude-sonnet-5-5, round 2 of 5: size differs: retail 588, built 596 (134 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    s16 a0;
    s16 a2;
    s32 a4;
    s32 a8;
    s32 aC;
    s16 a10;
    s16 a12;
    s16 a14;
    s16 a16;
    s16 a18;
    s16 a1A;
} PartX;

extern int D_800BCF90;

void func_80087EE0(s32 x, s32 y, s32 z) {
    int i;
    int base;
    int r;
    int px, py, pz;
    PartX *p;

    base = -300;
    i = 0;
    do {
        p = (PartX *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (p == 0)
            break;
        r = rand();
        px = x + (((r & 0xFF) - 128) << 12);
        py = y + ((((r >> 3) & 0xFF) - 128) << 12);
        pz = z + ((((r >> 6) & 0xFF) - 128) << 12);
        r = (r >> 8) | (r << 7);
        {
            int b = base + ((((r >> 3) & 0xFF) - 128) * 4);
            base -= 100;
            p->a0 = 10;
            p->a10 = ((r & 0xFF) - 128) * 4;
            p->a14 = (((r >> 6) & 0xFF) - 128) * 4;
            p->a16 = 0x96;
            p->a18 = 0x1C04;
            p->a1A = (i << 5) + ((r >> 1) & 0xFF) + 0x4B0;
            p->a2 = i + 0x4A;
            p->a4 = px;
            p->a8 = py;
            p->aC = pz;
            p->a12 = b;
        }
        i++;
    } while (i < 16);

    i = 0;
    do {
        p = (PartX *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (p == 0)
            break;
        r = rand();
        px = x + (((r & 0xFF) - 128) << 12);
        py = y + ((((r >> 3) & 0xFF) - 128) << 12);
        pz = z + ((((r >> 6) & 0xFF) - 128) << 12);
        r = (r >> 8) | (r << 7);
        p->a2 = i + 0x32;
        p->a10 = ((r & 0xFF) - 128) * 2;
        p->a12 = ((((r >> 3) & 0xFF) - 128) * 2) - 0x100;
        p->a14 = (((r >> 6) & 0xFF) - 128) * 2;
        p->a16 = 0x95;
        p->a1A = (i << 1) + (r & 0x1F) + 0x28;
        p->a0 = 0;
        p->a4 = px;
        p->a8 = py;
        p->aC = pz;
        p->a18 = 0;
        i++;
    } while (i < 8);
}
