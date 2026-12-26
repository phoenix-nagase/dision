#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

RadarTransform *radarTransform;
extern ParticlePools *particlePools;

void projectWeaponRadarBlips(void)
{
    s32 range = sharedHudState.radarRange;
    s32 i = 0;
    u32 dx;
    ParticlePools *objects;
    u32 flags;
    u32 bit;
    u32 dz;
    s32 x;
    s32 y;
    Unk800BD080_C8 *e;
    RadarBlip *q;

    for (; i < 0x20; i++) {
        q = &particleRadarBlips[i];
        q->flags = 0;
        objects = particlePools;
        flags = ~objects->weaponProjectileMask;
        bit = 1u << i;
        if ((flags & bit) == 0) {
            u32 rotatedX, rotatedZ;

            e = &objects->weaponProjectiles[i];
            dx = (u32)(e->positionX >> 12) - radarTransform->worldX;
            dz = (u32)radarTransform->worldZ - (e->positionZ >> 12);
            /* Keep the low word of each dot product before the signed shift. */
            rotatedX = dx * radarTransform->cosHeading + dz * radarTransform->sinHeading;
            x = (s32)((u32)((s32)rotatedX >> 12) << 5) / range;
            rotatedZ = -dx * radarTransform->sinHeading + dz * radarTransform->cosHeading;
            y = (s32)((u32)((s32)rotatedZ >> 12) << 5) / range;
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
