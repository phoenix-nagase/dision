#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

RadarTransform *radarTransform;
extern ParticlePools *particlePools;

void func_8003DCF0(void)
{
    s32 d = sharedHudState.radarRange;
    s32 i = 0;
    s32 dx;
    s32 flags;
    s32 dz;
    s32 x;
    s32 y;
    Unk800BD080_C8 *e;
    RadarBlip *q;

    for (; i < 0x20; i++) {
        q = &particleRadarBlips[i];
        q->flags = 0;
        flags = ~particlePools->weaponProjectileMask;
        if (!(flags & (1 << i))) {
            e = (Unk800BD080_C8 *)((char *)particlePools + 0xC8) + i;
            dx = (e->positionX >> 12) - radarTransform->f0;
            dz = radarTransform->f4 - (e->positionZ >> 12);
            x = (((dx * radarTransform->fC + dz * radarTransform->f8) >> 12) << 5) / d;
            y = (((-dx * radarTransform->f8 + dz * radarTransform->fC) >> 12) << 5) / d;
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
