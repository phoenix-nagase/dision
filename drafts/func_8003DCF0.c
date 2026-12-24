#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

Unk800BCFB0 *D_800BCFB0;
extern ParticlePools *particlePools;

void func_8003DCF0(void)
{
    s32 d = sharedHudState.f1C;
    s32 i = 0;
    s32 dx;
    s32 flags;
    s32 dz;
    s32 x;
    s32 y;
    Unk800BD080_C8 *e;
    RadarBlip *q;

    for (; i < 0x20; i++) {
        q = &D_800C68E0[i];
        q->flags = 0;
        flags = ~particlePools->f1548;
        if (!(flags & (1 << i))) {
            e = (Unk800BD080_C8 *)((char *)particlePools + 0xC8) + i;
            dx = (e->f1C >> 12) - D_800BCFB0->f0;
            dz = D_800BCFB0->f4 - (e->f24 >> 12);
            x = (((dx * D_800BCFB0->fC + dz * D_800BCFB0->f8) >> 12) << 5) / d;
            y = (((-dx * D_800BCFB0->f8 + dz * D_800BCFB0->fC) >> 12) << 5) / d;
            if ((u32)(x + 0x1F) < 0x3F && (u32)(y + 0x1F) < 0x3F) {
                dx = x + 0x2C;
                dz = y + 0x2E;
                q->x = dx;
                q->y = dz;
                q->style = 2;
                q->color = 0;
                q->flags = q->flags | 1;
            }
        }
    }
}
