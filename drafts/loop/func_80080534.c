/* claude-sonnet-5-5, round 2 of 5: size differs: retail 536, built 552 (132 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

void func_80080534(s32 *a0, s32 *a1)
{
    s32 x = a0[0];
    s32 y = a0[1];
    s32 z = a0[2];
    s32 *p;
    Unk800BCF90_33C0 *q;
    int i;
    int bx, by, bz;
    int r;
    int r2;
    char *e;

    p = (s32 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (p) {
        p[0] = 0xEFFFF;
        p[1] = x;
        p[2] = y;
        p[3] = z;
        *(s16 *)((char *)p + 0x16) = 0;
        p[6] = 0x1000100;
    }
    q = func_8007FDB4((s32 *)(D_800BCF90 + 0x33C0), 1, 6);
    i = 0;
    if (q) {
        r2 = rand();
        *(s16 *)q = 0;
        *((s16 *)q + 1) = (r2 & 3) + 9;
        q->f4 = x;
        q->f8 = y;
        q->fC = z;
        q->f14 = 0;
        q->f16 = (r2 & 0x3F) + 0x190;
    }
    bx = a1[0] >> 9;
    by = a1[1] >> 9;
    bz = (a1[2] >> 9) - 0x80;
    do {
        e = (char *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (!e)
            break;
        *(s16 *)e = 0;
        *(s16 *)(e + 2) = i + 0x20;
        r = rand();
        *(s32 *)(e + 4) = x + (((r & 0xFF) - 0x80) << 8);
        *(s32 *)(e + 8) = y + ((((r >> 3) & 0xFF) - 0x80) << 8);
        *(s32 *)(e + 0xC) = z + ((((r >> 6) & 0xFF) - 0x80) << 8);
        r = (r >> 8) | (r << 7);
        *(s16 *)(e + 0x10) = bx - 0x80 + (r & 0xFF);
        *(s16 *)(e + 0x12) = by + (((r >> 3) & 0xFF) - 0x100);
        *(s16 *)(e + 0x14) = bz + ((r >> 6) & 0xFF);
        if (i < 2) {
            *(s16 *)(e + 0x16) = 0x93;
            *(s16 *)(e + 0x18) = 0x1504;
            *(s16 *)(e + 0x1A) = (r & 0x1F) + 0xF0;
        } else {
            *(s16 *)(e + 0x16) = 0x188;
            *(s16 *)(e + 0x18) = 0;
            *(s16 *)(e + 0x1A) = i + 0x14;
        }
        i++;
    } while (i < 8);
}
