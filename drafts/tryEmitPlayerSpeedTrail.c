#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern AxisFilter *flightAxisFilter;
void recordAndEmitPresetTrailParticle(void *, void *, int);

void tryEmitPlayerSpeedTrail(s32 missionSlot, s32 stageEntryId)
{
    s32 throttleLimit;
    s32 speedLimit;
    s32 preset;
    VECTOR *velocity;
    VECTOR *pos;
    s32 x, y, z;

    if (missionSlot != 58) {
        if (stageEntryId != 25 && stageEntryId != 26)
            return;
        throttleLimit = 3072;
        speedLimit = 60;
    } else {
        throttleLimit = 1920;
        speedLimit = 30;
    }
    preset = missionSlot == 58 ? 5 : stageEntryId - 19;
    if (flightAxisFilter->throttle < throttleLimit)
        return;
    velocity = &(*sceneObjectSlots)->velocity;
    x = velocity->vx;
    y = velocity->vy;
    z = velocity->vz;
    if (gteVectorLength(x >> 12, y >> 12, z >> 12) < speedLimit)
        return;
    pos = (VECTOR *)0x1F800000;
    pos->vx = (*sceneObjectSlots)->position.vx;
    pos->vy = (*sceneObjectSlots)->position.vy;
    pos->vz = (*sceneObjectSlots)->position.vz;
    if ((u32)(stageEntryId - 25) >= 3) {
        pos->vx -= x - (x >> 2);
        pos->vy -= y - (y >> 2);
        pos->vz -= z - (z >> 2);
    }
    recordAndEmitPresetTrailParticle(pos, velocity, preset);
}
