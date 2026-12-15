#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s16 D_800104AC[];

s32 func_8002EA74(s32 a, s32 b, void *c)
{
    Unk8002DEC8 *s;
    Unk8002DEC8 *d;
    u8 k;
    s32 co, si, t;

    if (a == 0xFF) {
        return a;
    }
    if (b == 0xFF) {
        return 0xFF;
    }
    s = (Unk8002DEC8 *)&D_800C5830[a];
    s->b |= 0x10;
    d = (Unk8002DEC8 *)&D_800C5830[b];
    d->b |= 0x10;
    d->fC = s->fC;
    if (d->x < 0) {
        k = 1;
    } else {
        k = ((u16)d->y >> 14) & 2;
    }
    t = ((Unk8002E8DC *)c)->fA;
    if (t > 0x400) {
        d->x = 0;
        d->y = 0;
    } else if (t < -0x400) {
        d->x = s->x;
        d->y = s->y;
        s->x = 0;
        s->y = 0;
    } else {
        t = ((t + 0x400) * 2) & 0x3FFF;
        d->x = (s->x * (co = D_800104AC[t + 0x1000])) >> 14;
        d->y = (s->y * co) >> 14;
        s->x = (s->x * (si = D_800104AC[t])) >> 14;
        s->y = (s->y * si) >> 14;
    }
    if (k == 1) {
        d->x = -d->x;
    } else if (k == 2) {
        d->y = -d->y;
    } else if (d->x > d->y) {
        d->y = -d->y;
    } else {
        d->x = -d->x;
    }
    return a;
}
