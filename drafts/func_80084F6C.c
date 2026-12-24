#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern AxisFilter *flightAxisFilter;
void recordAndEmitPresetTrailParticle(void *, void *, int);

void func_80084F6C(s32 a, s32 b)
{
    s32 lim;
    s32 k;
    s32 mode;
    s32 *p;
    s32 *q;
    s32 x, y, z;

    if (a != 0x3A) {
        if ((u32)(b - 0x19) >= 2)
            return;
        lim = 0xC00;
        k = 0x3C;
        mode = b - 0x13;
    } else {
        lim = 0x780;
        k = 0x1E;
        mode = 5;
    }
    if (flightAxisFilter->throttle < lim)
        return;
    p = (s32 *)&(*sceneObjectSlots)->velocity;
    x = p[0];
    y = p[1];
    z = p[2];
    if (gteVectorLength(x >> 12, y >> 12, z >> 12) < k)
        return;
    q = (s32 *)0x1F800000;
    q[0] = (*sceneObjectSlots)->position.vx;
    q[1] = (*sceneObjectSlots)->position.vy;
    q[2] = (*sceneObjectSlots)->position.vz;
    if ((u32)(b - 0x19) >= 3) {
        q[0] -= x - (x >> 2);
        q[1] -= y - (y >> 2);
        q[2] -= z - (z >> 2);
    }
    recordAndEmitPresetTrailParticle(q, p, mode);
}
