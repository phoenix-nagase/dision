#include "ace3/hud_render.h"

PrimaryObjectBinding *primaryObjectBindings;

s32 stepDirectLeveling(s32 idx)
{
    SceneObject *p;
    PrimaryFlightProfile *params;
    ObjectController *q;
    s32 step, angle;
    s32 high, low;
    s32 bits;

    p = sceneObjectSlots[idx];
    q = objectControllers + idx;
    params = primaryObjectBindings[idx].flightParams;
    q->pendingTurn.vz = 0;
    q->pendingTurn.vy = 0;
    q->pendingTurn.vx = 0;

    angle = p->rotation.vz;
    bits = (u16)p->rotation.vz;
    if (angle != 0) {
        step = -angle;
        high = (s16)params->baseRollRate;
        if (high < step)
            step = high;
        low = -high;
        if (step < low)
            step = low;
        p->rotation.vz = bits + step;
        return 1;
    }

    angle = p->rotation.vx;
    bits = (u16)p->rotation.vx;
    if (angle != 0) {
        step = -angle;
        high = (s16)params->maxPitchRate;
        if (high < step)
            step = high;
        low = (s16)params->minPitchRate;
        if (step < low)
            step = low;
        p->rotation.vx = bits + step;
        return 1;
    }
    return 0;
}

s32 requestLocalGoalTurn(s32 objectSlot, VECTOR *localGoal, s16 angleLimit, SVECTOR *turn)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];

    if (angleLimit < 0x80)
        return 0;
    turn->vx = angleAtan2(-localGoal->vy, localGoal->vz);
    turn->vy = angleAtan2(localGoal->vx, localGoal->vz);
    if (angleLimit < 0x300) {
        turn->vz = -e->rotation.vz;
    } else if (angleLimit >= 0x1FFF) {
        turn->vz = 0;
    } else {
        turn->vz = angleAtan2(localGoal->vx, -localGoal->vy);
        if (turn->vx < 0) {
            if (turn->vx >= -0x3FF) {
                if (turn->vy < 0x200) {
                    if (turn->vy >= -0x1FF)
                        turn->vz += 0x2000;
                }
            }
        }
        turn->vz &= 0x3FFF;
        turn->vx &= 0x3FFF;
        if (turn->vz >= 0x2000)
            turn->vz -= 0x4000;
        if (turn->vx >= 0x2000)
            turn->vx -= 0x4000;
    }
    p->pendingTurn.vz = turn->vz;
    if ((u16)(turn->vz + 0x7F) < 0xFF) {
        p->pendingTurn.vx = turn->vx;
        if ((u16)(turn->vx + 0x7F) < 0xFF)
            p->pendingTurn.vy = turn->vy;
    }
    return 1;
}

s32 requestPitchForHeight(s32 objectSlot, VECTOR *goal)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    s32 ang;
    s32 lim;

    p->pendingTurn.vz = -e->rotation.vz;
    if (p->pendingTurn.vz != 0)
        return 1;
    ang = angleAtan2(-((goal->vy - e->position.vy) >> 12), 0x800);
    lim = primaryObjectBindings[objectSlot].flightParams->heightPitchLimit;
    if (lim == 0)
        lim = 0xE38;
    if (ang > lim)
        ang = lim;
    lim = -lim;
    if (ang < lim)
        ang = lim;
    if (ang > 0 && ang < 8)
        ang = 8;
    if (ang < 0 && ang > -8)
        ang = -8;
    p->pendingTurn.vx = ang - e->rotation.vx;
    return 1;
}

s32 stepBankedHeading(s32 index, VECTOR *target)
{
    PrimaryFlightProfile *params = primaryObjectBindings[index].flightParams;
    SceneObject *entity = sceneObjectSlots[index];
    ObjectController *state = &objectControllers[index];
    s16 limit = params->bankAngleLimit;
    s16 delta;
    s16 turn;
    s16 step;
    s32 signedStep;

    if ((s16)params->bankAngleLimit > 0x1000)
        limit = 0x1000;
    if (limit == 0)
        limit = 0x1000;
    turn = (angleAtan2((target->vx - entity->position.vx) >> 12,
                       (target->vz - entity->position.vz) >> 12) - (u16)entity->rotation.vy) & 0x3FFF;
    delta = turn;
    if (delta == 0)
        return 0;
    /* Sign-extend the wrapped 14-bit turn before clamping. */
    if (turn >= 0x2000)
        delta |= 0xC000;
    if (delta < -limit)
        delta = -limit;
    else if (limit < delta)
        delta = limit;
    state->pendingTurn.vz = delta - entity->rotation.vz;
    step = ((s16)params->maxPitchRate * entity->rotation.vz) >> 12;
    signedStep = step;
    if ((signedStep < 0 ? -signedStep : signedStep) < params->yawStep) {
        if (signedStep < 0)
            step = -params->yawStep;
        else
            step = params->yawStep;
    }
    if (__builtin_abs(delta) < __builtin_abs(step))
        step = delta;
    entity->rotation.vy += step;
    return 1;
}

void foldObjectAngles(unsigned short *a0)
{
    if ((short)a0[0] >= 0x1001) {
        a0[0] = 0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[0] < -0x1000) {
        a0[0] = -0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[1] >= 0x2000) {
        a0[1] = a0[1] - 0x4000;
    }
    if ((short)a0[1] < -0x2000) {
        a0[1] = a0[1] + 0x4000;
    }
    if ((short)a0[2] >= 0x2000) {
        a0[2] = a0[2] - 0x4000;
    }
    if ((short)a0[2] < -0x2000) {
        a0[2] = a0[2] + 0x4000;
    }
}

s32 updateObjectRollRate(s32 index, s32 distance)
{
    PrimaryObjectBinding *h = primaryObjectBindings;
    ObjectController *p = &objectControllers[index];
    PrimaryFlightProfile *q = h[index].flightParams;
    s32 scale = h[index].behaviorParams->responseScale + 1;
    s32 speed = (s16)q->baseRollRate;
    s16 limit = (speed * 3 + ((speed * scale) >> 3)) >> 2;

    int negativeStep;
    int positiveStep;

    if (distance >= 0) {
        u16 v = p->rollRate;
        if ((s16)v < -1) {
            p->rollRate = (s16)v >> 1;
        } else if ((s16)v * 2 >= distance) {
            p->rollRate = distance >> 1;
        } else {
            positiveStep = distance;
            if (distance >= limit)
                positiveStep = limit;
            p->rollRate = v + 1 + ((positiveStep * scale) >> 8);
        }
        if (limit < p->rollRate)
            p->rollRate = limit;
    } else {
        u16 v = p->rollRate;
        if ((s16)v > 0) {
            p->rollRate = (s16)v >> 1;
        } else if (distance >= (s16)v * 2) {
            p->rollRate = distance >> 1;
        } else {
            negativeStep = -limit < distance ? distance : -limit;
            p->rollRate = v + ((negativeStep * scale) >> 8);
        }
        if (-limit > p->rollRate)
            p->rollRate = -limit;
    }
    return p->rollRate;
}

s32 updateObjectPitchRate(s32 index, s32 distance)
{
    ObjectController *p = &objectControllers[index];
    PrimaryFlightProfile *q = primaryObjectBindings[index].flightParams;

    if (distance >= 0) {
        u16 s = p->pitchRate;
        if ((s16)s < -1) {
            p->pitchRate = (s16)s >> 1;
        } else if ((s16)s * 2 >= distance) {
            p->pitchRate = distance >> 1;
        } else {
            s32 step = distance;
            if (distance >= (s16)q->maxPitchRate)
                step = (s16)q->maxPitchRate;
            if (primaryObjectBindings[index].behaviorParams->responseScale >= (stageScene->sceneTicks & 3))
                p->pitchRate = s + 1 + (step >> 4);
        }
        if (p->pitchRate > (s16)q->maxPitchRate)
            p->pitchRate = q->maxPitchRate;
    } else {
        u16 s = p->pitchRate;
        if ((s16)s > 0) {
            p->pitchRate = (s16)s >> 1;
        } else if (distance >= (s16)s * 2) {
            p->pitchRate = distance >> 1;
        } else {
            if (distance <= (s16)q->minPitchRate)
                distance = (s16)q->minPitchRate;
            if (primaryObjectBindings[index].behaviorParams->responseScale >= (stageScene->sceneTicks & 3))
                p->pitchRate = s + (distance >> 4);
        }
        if (p->pitchRate < (s16)q->minPitchRate)
            p->pitchRate = q->minPitchRate;
    }
    return p->pitchRate;
}

s32 updateObjectYawRate(s32 objectSlot, s32 yawDelta)
{
    ObjectController *p = &objectControllers[objectSlot];
    PrimaryFlightProfile *e = primaryObjectBindings[objectSlot].flightParams;

    if (yawDelta == 0) {
        p->yawRate = 0;
    } else if (yawDelta > 0) {
        if (yawDelta < e->yawStep)
            p->yawRate = yawDelta;
        else
            p->yawRate = e->yawStep;
    } else {
        if (-e->yawStep >= yawDelta)
            p->yawRate = -e->yawStep;
        else
            p->yawRate = yawDelta;
    }
    return p->yawRate;
}

void applyPendingObjectTurn(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];
    ObjectSlotState *q = objectSlotState[objectSlot];
    s32 v;

    if (q != 0 && q->playerDistance < 0x4000) {
        if (p->pendingTurn.vx >= 0x800)
            e->modelFlags |= 8;
        {
            s32 w = p->pendingTurn.vz;
            if (w < 0)
                w = -w;
            if (w >= 0x1000)
                e->modelFlags |= 8;
        }
        if (p->pendingTurn.vx == 0 && p->pendingTurn.vz == 0)
            e->modelFlags &= ~8;
    } else {
        e->modelFlags &= ~8;
    }
    v = updateObjectPitchRate(objectSlot, p->pendingTurn.vx);
    if (v != 0) {
        e->orientationDelta.vx = v;
        e->motionAndHitFlags |= 0x800000;
        p->pendingTurn.vx -= v;
    }
    v = updateObjectRollRate(objectSlot, p->pendingTurn.vz);
    if (v != 0) {
        e->rotation.vz += v;
        p->pendingTurn.vz -= v;
    }
    v = updateObjectYawRate(objectSlot, p->pendingTurn.vy);
    if (v != 0) {
        e->orientationDelta.vy = v;
        e->motionAndHitFlags |= 0x800000;
        p->pendingTurn.vy -= v;
    }
    foldObjectAngles((unsigned short *)&e->rotation);
}
