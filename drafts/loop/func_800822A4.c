/* claude-sonnet-5-5, round 5 of 7: 86 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

void func_800822A4(void *a0, void *a1, void *a2, unsigned int a3)
{
    s32 *p = (s32 *)a0;
    s32 *v = (s32 *)a1;
    s32 vx, vy, vz;
    s32 px, py, pz;
    s32 r;
    Unk800BCF90_33C0 *e;
    Unk800BCF90_33C0 *e2;
    Unk800BCF90_33C0 *e3;

    vx = v[0];
    vy = v[1];
    vz = v[2];
    px = p[0] + vx + (((rand() & 0x3F) - 0x20) << 12);
    py = p[1] + vy + (((rand() & 0x3F) - 0x20) << 12);
    vx >>= 9;
    vy >>= 9;
    pz = p[2] + vz + (((rand() & 0x3F) - 0x20) << 12);
    vz >>= 9;
    r = rand();
    if ((unsigned int)a2 == 1) {
        func_80082D80((VECTOR *)a0, 0x200);
        goto tail;
    }
    e = func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (e) {
        e->f0 = 0x100000;
        e->f14 = 0;
        e->f16 = 0;
        ((s16 *)e)[12] = 0x100;
        ((s16 *)e)[13] = (r & 0xF) + 0x5A;
        e->f4 = px;
        e->f8 = py;
        e->fC = pz;
        ((s16 *)e)[11] = 0;
    }
    e2 = func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (e2) {
        e2->f0 = 0x640000;
        ((s16 *)e2)[8] = -vx - 0x40 + (r & 0x7F);
        ((s16 *)e2)[9] = ((r >> 3) & 0x7F) - 0xB0;
        ((s16 *)e2)[11] = 0x80;
        ((s16 *)e2)[12] = 0x210;
        e2->f4 = px;
        e2->f8 = py;
        e2->fC = pz;
        ((s16 *)e2)[10] = -vz - 0x40 + ((r >> 6) & 0x7F);
        ((s16 *)e2)[13] = (r & 0x3F) + 0x44;
    }
tail:
    if (r & 1) {
        e3 = func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (e3) {
            e3->f0 = 0x180000;
            e3->f4 = px;
            e3->f8 = py;
            e3->fC = pz;
            r = rand();
            ((s16 *)e3)[8] = -vx - 0x80 + (r & 0xFF);
            ((s16 *)e3)[9] = -vy - 0x80 + ((r >> 3) & 0xFF);
            ((s16 *)e3)[10] = -vz - 0x80 + ((r >> 6) & 0xFF);
            ((s16 *)e3)[11] = 0x188;
            ((s16 *)e3)[12] = 0;
            ((s16 *)e3)[13] = (r & 7) + 0x10;
        }
    }
}
