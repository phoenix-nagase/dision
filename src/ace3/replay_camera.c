#include "ace3/flight_replay.h"

void setReplayPlayerPoseAndDelta(T_796B8 *p, T2_796B8 *q)
{
    StageCamera *d = stageScene->activeCamera;
    D_796B8 *v;
    T2_796B8 *r;

    d->replayPlayerX = p->positionX;
    v = (D_796B8 *)&d->replayPlayerX;
    v->positionY = p->positionY;
    v->positionZ = p->positionZ;
    v->angleX = p->angleX;
    v->angleY = p->angleY;
    v->angleZ = p->angleZ;

    d->replayPlayerDeltaX = q->deltaX;
    r = (T2_796B8 *)&d->replayPlayerDeltaX;
    r->deltaY = q->deltaY;
    r->deltaZ = q->deltaZ;
}

void setReplayTarget(T_796B8 *p, T2_796B8 *q, int mode)
{
    StageCamera *d;
    D_796B8 *v;
    T2_796B8 *r;

    if (p && mode) {
        d = stageScene->activeCamera;
        d->replayTargetX = p->positionX;
        v = (D_796B8 *)&d->replayTargetX;
        v->positionY = p->positionY;
        v->positionZ = p->positionZ;
        v->angleX = p->angleX;
        v->angleY = p->angleY;
        v->angleZ = p->angleZ;

        d->replayTargetDeltaX = q->deltaX;
        r = (T2_796B8 *)&d->replayTargetDeltaX;
        r->deltaY = q->deltaY;
        r->deltaZ = q->deltaZ;
        if (!stageScene->activeCamera->replayTargetMode)
            stageScene->activeCamera->restartReplayShot = 1;
        stageScene->activeCamera->replayTargetMode = mode;
    } else {
        stageScene->activeCamera->replayTargetMode = 0;
    }
}

void tryStartTargetTrackingCamera(s32 targetId)
{
    SceneObject **tbl;
    StageCamera *p;
    s32 idx;

    if (~playerFlightState->controlFlags & 1)
        return;
    if (targetId < 0)
        return;
    idx = targetId & 0x3F;
    if (gameDisplayState->targetTrackingEnabled == 0)
        return;
    tbl = sceneObjectSlots;
    if (~tbl[idx]->flags & 0x4000)
        return;
    p = stageScene->activeCamera;
    p->trackingSlot = idx;
    setCameraMode(p, 0x800, tbl[0]);
    setStageHudVisible(0);
}

DisplayScene *displayScene;

void initStageCamera(void)
{
    StageScene *p = stageScene;
    StageEnvironment *env = p->terrain.environment;
    SVECTOR *arg = (SVECTOR *)((char *)displayScene->secondary.effects + 4);

    initCamera(p->activeCamera, 0x128, env->depthCueNear, env->depthCueFar, arg);
}

void setMovieCameraMode(void) {
    setCameraMode(stageScene->activeCamera, 0x1000, *sceneObjectSlots);
    setStageHudVisible(0);
}

void setMissionTransitionCameraMode(void) {
    setCameraMode(stageScene->activeCamera, 0x2000, *sceneObjectSlots);
    setStageHudVisible(0);
}

void predictReplaySubjectPosition(ReplayCameraSubject *a0, s32 a1, s32 *a2)
{
    s32 *p = a0->subjectDelta;
    s32 *b;
    s32 x, y, z;
    s32 ox, oy, oz;

    b = (s32 *)a0->subjectPose;
    x = p[0] >> 5;
    y = p[1] >> 5;
    z = p[2] >> 5;
    gte_lddp(a1);
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    gte_gpf0();
    x = b[0];
    y = b[1];
    z = b[2];
    gte_stMAC123(ox, oy, oz);
    a2[0] = ox + x;
    a2[1] = oy + y;
    a2[2] = oz + z;
}

void offsetAlongReplaySubjectZ(ReplayCameraSubject *a0, s32 a1, s32 a2, s32 *a3)
{
    VECTOR v;
    MATRIX m;
    SVECTOR sv;
    MATRIX *pm;
    ReplaySubjectPose *obj;
    s32 x, y, z;
    s32 ox, oy, oz;

    obj = a0->subjectPose;
    pm = &m;
    buildYxzRotationQ12((SVECTOR *)&obj->pitch, pm);
    gte_SetRotMatrix(pm);
    a1 >>= 5;
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = a1;
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    /* Four statements, not gte_ldIR0123: with one statement the three loads fold into its operands. */
    gte_lddp(a2);
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    gte_gpf0();
    x = obj->position[0];
    y = obj->position[1];
    z = obj->position[2];
    gte_stMAC123(ox, oy, oz);
    a3[0] = ox + x;
    a3[1] = oy + y;
    a3[2] = oz + z;
}

int getScaledReplayDeltaLength(void *arg)
{
    int *p = ((ReplayCameraSubject *)arg)->subjectDelta;
    return gteVectorLength(p[0], p[1], p[2]) * 8;
}

s32 probeCameraGroundHeight(s32 *a0, s16 *a1, s32 *a2) {
    s32 x;
    s32 a;
    s32 b;
    s32 r;
    s32 v0[4];
    s32 v1[4];
    s32 out[4];
    u16 *p;
    u16 *t;

    x = a0[0];
    a = (x >> 23) + 0x80;
    b = a0[2] >> 23;
    t = stageScene->terrain.tileMap;
    b = b + 0x80;
    if (a < 0) {
        a &= 7;
    }
    if (b < 0) {
        b &= 7;
    }
    if (a >= 256) {
        a = (a & 7) + 0xF8;
    }
    if (b >= 256) {
        b = (b & 7) + 0xF8;
    }
    if ((t[a + (b << 8)] & 0x1FF) == 0) {
        if (a1 != 0) {
            a1[0] = 0;
            a1[1] = -0x1000;
            a1[2] = 0;
        }
        return 0;
    }
    v0[0] = x;
    v0[1] = 0xFF448000;
    v0[2] = a0[2];
    v1[0] = a0[0];
    v1[1] = 0;
    v1[2] = a0[2];
    r = castTerrainAtStart(v0, v1, out, 0x1F800000);
    if (r <= 0x7FFFFFFE) {
        if (a1 != 0) {
            p = hitNormal;
            a1[0] = p[0];
            a1[1] = p[1];
            a1[2] = p[2];
        }
        if (a2 != 0) {
            *a2 = hitSurface;
        }
        return out[1];
    }
    if (a1 != 0) {
        a1[0] = 0;
        a1[1] = -0x1000;
        a1[2] = 0;
    }
    if (a2 != 0) {
        *a2 = 0;
    }
    return 0;
}

s32 terrainHeightCorrection(s32 *pos)
{
    s16 normal[4];
    s32 surface;
    s32 t;
    t = probeCameraGroundHeight(pos, normal, &surface);
    t -= 0x84000;
    t -= pos[1];
    if (t < 0)
        return t;
    return 0;
}

void clampCameraPosition(int *min, int *max, int *v)
{
    if (v[0] < min[0]) {
        v[0] = min[0];
    }
    if (v[1] < min[1]) {
        v[1] = min[1];
    }
    if (v[2] < min[2]) {
        v[2] = min[2];
    }
    if (v[0] > max[0]) {
        v[0] = max[0];
    }
    if (v[1] > max[1]) {
        v[1] = max[1];
    }
    if (v[2] > max[2]) {
        v[2] = max[2];
    }
}

void q12VectorToPitchYaw(int *v, short *out);

void buildReplayTargetOffsetPose(ReplayCameraSubject *a, s32 *b, s32 *c)
{
    MATRIX m;
    SVECTOR s;
    VECTOR v;
    VECTOR *pv;
    SVECTOR *rot;
    s16 *sv;
    s32 *o;
    s32 tx, ty, tz;
    s32 x, y, z;

    pv = &v;
    v.vx = ((s32 *)a->otherPosition)[0] - a->subjectPose->position[0];
    v.vy = ((s32 *)a->otherPosition)[1] - a->subjectPose->position[1];
    v.vz = ((s32 *)a->otherPosition)[2] - a->subjectPose->position[2];
    rot = (SVECTOR *)(c + 4);
    q12VectorToPitchYaw((int *)pv, (short *)rot);
    buildYxzRotationQ12(rot, &m);
    gte_SetRotMatrix(&m);
    x = b[0] >> 6;
    y = b[1] >> 6;
    z = b[2] >> 6;
    sv = a->cameraOffset;
    tx = sv[0];
    ty = sv[1];
    tz = sv[2];
    s.vx = tx + x;
    s.vy = ty + y;
    s.vz = tz + z;
    gte_ldv0(&s);
    gte_rtv0();
    gte_stlvnl(pv);
    tx = v.vx << 6;
    ty = v.vy << 6;
    tz = v.vz << 6;
    o = a->subjectPose->position;
    x = o[0];
    y = o[1];
    z = o[2];
    c[0] = tx + x;
    c[1] = ty + y;
    c[2] = tz + z;
}

void buildReplaySweepPose(ReplayCameraSubject *camera, s32 scale, SVECTOR *rot, s32 *pose)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR out;
    s32 len;
    s32 x, y, z;
    s32 bx, by, bz;
    s32 *base;

    len = (camera->cameraOffset[2] * scale) >> 18;
    if (len > 0x7FFF) {
        len = 0x7FFF;
    }
    if (len < -0x8000) {
        len = -0x8000;
    }
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = len;
    buildYxzRotationQ12(rot, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&out);
    base = camera->subjectPose->position;
    bx = base[0];
    x = bx + (out.vx << 12);
    by = base[1];
    y = by + (out.vy << 12);
    bz = base[2];
    z = bz + (out.vz << 12);
    ((SVECTOR *)(pose + 4))->vx = rot->vx;
    ((SVECTOR *)(pose + 4))->vy = rot->vy;
    ((SVECTOR *)(pose + 4))->vz = rot->vz;
    pose[0] = x;
    pose[1] = y;
    pose[2] = z;
}

void aimCameraAtTarget(ReplayCameraSubject *camera, s32 *position, s32 *pose)
{
    s32 delta[3];
    s32 x, y, z;
    s32 targetX, targetY, targetZ;
    s32 *target;

    target = camera->subjectPose->position;
    targetX = target[0];
    targetY = target[1];
    x = position[0];
    y = position[1];
    z = position[2];
    targetZ = target[2];
    delta[0] = targetX - x;
    delta[1] = targetY - y;
    delta[2] = targetZ - z;
    q12VectorToPitchYaw(delta, (short *)(pose + 4));
    pose[0] = position[0];
    pose[1] = position[1];
    pose[2] = position[2];
}

s32 stepReplayFixedPose(ReplayCameraSubject *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->angleX = a0->subjectPose->pitch;
        p->angleY = a0->subjectPose->yaw;
        p->angleZ = a0->subjectPose->roll;
        if (n > 0) {
            a = 0xC;
            if (n < 0xD) {
                a = n >> 1;
            }
            p->durationFrames = n - a;
        } else {
            a = gameDisplayState->presentationCount & 0xF;
            p->durationFrames = a + 0x32;
        }
        predictReplaySubjectPosition(a0, a << 5, &p->positionX);
        p->positionX += a0->cameraOffset[0] << 6;
        p->positionY += a0->cameraOffset[1] << 6;
        p->positionZ += a0->cameraOffset[2] << 6;
        p->phase = 1;
        break;
    case 1:
        p->elapsedFrames++;
        if (p->elapsedFrames >= p->durationFrames) {
            if (n > 0) {
                ret = 1;
            } else {
                p->phase = 0;
            }
        }
    }
    return ret;
}

s32 stepReplayFixedPositionTracking(ReplayCameraSubject *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        if (n > 0) {
            a = 0x1E;
            if (n < 0x1F) {
                a = n >> 1;
            }
            p->durationFrames = n - a;
        } else {
            a = gameDisplayState->presentationCount & 0x1F;
            a += 0x1E;
            p->durationFrames = a + 0x5A;
        }
        predictReplaySubjectPosition(a0, a << 5, &p->positionX);
        p->positionX += a0->cameraOffset[0] << 5;
        p->positionY += a0->cameraOffset[1] << 5;
        p->positionZ += a0->cameraOffset[2] << 5;
        p->phase = 1;
    case 1:
        aimCameraAtTarget(a0, &p->positionX, &p->positionX);
        p->elapsedFrames++;
        if (p->elapsedFrames >= p->durationFrames) {
            if (n > 0) {
                ret = 1;
            } else {
                p->phase = 0;
            }
        }
    }
    return ret;
}

s32 stepReplayOverhead(ReplayCameraSubject *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 t, y;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        if (n > 0)
            p->durationFrames = n;
        else
            p->durationFrames = 150;
        p->phase = 1;
    case 1:
        t = (p->elapsedFrames << 14) / p->durationFrames;
        if (t > 0x1000)
            t = 0x1000;
        t = (angleSinTable[(t * 2 - 0x1000) & 0x3FFF] >> 3) + 0x800;
        y = ((stageScene->activeCamera->depthCueNear - 1000) >> 1) + (a0->subjectPose->position[1] >> 12);
        if (y < 0)
            y = 0;
        if (y > 0x7FFF)
            y = 0x7FFF;
        t = ((y * t) >> 12) + 200;
        p->positionX = a0->subjectPose->position[0];
        p->positionY = a0->subjectPose->position[1] - (t << 12);
        p->positionZ = a0->subjectPose->position[2];
        p->angleX = -0x1000;
        p->angleY = 0;
        p->angleZ = 0;
        p->elapsedFrames++;
        if (n > 0 && p->elapsedFrames >= p->durationFrames)
            ret = 1;
    }
    return ret;
}

int stepReplayOrbit(ReplayCameraSubject *a0, ReplayCameraStepState *state, int n)
{
    int r = 0;
    int v;
    s32 *p;

    switch (state->phase) {
    case 0:
        state->elapsedFrames = 0;
        state->phase = 1;
        if (n > 0) {
            state->durationFrames = n;
        } else {
            state->durationFrames = 0x1C2;
        }
        state->f28 = getScaledReplayDeltaLength(a0);
        if (state->f28 <= 0x29FFF) {
            state->f28 = 0x2A000;
        }
        /* fall through */
    case 1:
        v = state->durationFrames >> 1;
        p = &state->positionX;
        offsetAlongReplaySubjectZ(a0, state->f28, -(((state->elapsedFrames - v) * 480) / v), p);
        state->positionX = state->positionX - (a0->cameraOffset[0] << 6);
        state->positionY = state->positionY - (a0->cameraOffset[1] << 6);
        state->positionZ = state->positionZ - (a0->cameraOffset[2] << 6);
        aimCameraAtTarget(a0, p, p);
        state->elapsedFrames = state->elapsedFrames + 1;
        if (state->elapsedFrames >= state->durationFrames) {
            if (n > 0) {
                r = 1;
            } else {
                state->phase = 0;
            }
        }
    }
    return r;
}

s32 stepReplaySweep(ReplayCameraSubject *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 t, scale, half, x, y;
    SVECTOR rot;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->phase = 1;
        if (n > 0)
            p->durationFrames = n;
        else
            p->durationFrames = 320;
        p->variantBits = gameDisplayState->presentationCount & 255;
        /* fall through */
    case 1:
        half = p->durationFrames >> 1;
        t = (p->elapsedFrames - half) * 4096 / half;
        scale = 0x4000 - angleSinTable[(AXIS_ABS(t) + 0x1000) & 0x3FFF];
        scale = scale * ((p->variantBits & 3) + 1) + 0x1000;
        y = x = 0;
        if (p->variantBits & 0x80) {
            x = t;
            if (!(p->variantBits & 0x40))
                x = -x;
        }
        if (p->variantBits & 0x20) {
            y = t;
            if (!(p->variantBits & 0x10))
                y = -y;
        }
        rot.vx = x;
        rot.vy = y;
        rot.vz = 0;
        buildReplaySweepPose(a0, scale, &rot, &p->positionX);
        if (p->variantBits & 8) {
            if (p->variantBits & 4)
                p->angleZ = a0->subjectPose->roll;
            else
                p->angleZ = -a0->subjectPose->roll;
        }
        p->elapsedFrames++;
        if (p->elapsedFrames >= p->durationFrames) {
            if (n > 0)
                ret = 1;
            else
                p->phase = 0;
        }
    }
    return ret;
}

int stepReplayFrontOrRearView(ReplayCameraSubject *a0, ReplayCameraStepState *state, s32 a2)
{
    s32 *p;
    s32 t;
    s32 x;
    s32 v;
    int ret;

    v = state->phase;
    ret = 0;
    if (v != 0) {
        if (v != 1)
            return ret;
    } else {
        state->elapsedFrames = 0;
        state->phase = 1;
        if (a2 > 0) {
            state->durationFrames = a2;
        } else {
            state->durationFrames = 0xF0;
        }
        state->f28 = getScaledReplayDeltaLength(a0);
        t = gameDisplayState->presentationCount;
        state->variantBits = t & 0xF;
        if (t & 1) {
            if (state->f28 < 0x4000)
                state->f28 = 0x4000;
        } else {
            if (!(state->f28 > 0x30FFF))
                state->f28 = 0x31000;
        }
    }

    if (state->variantBits & 1)
        x = -0x80;
    else
        x = 0x80;
    p = &state->positionX;
    offsetAlongReplaySubjectZ(a0, state->f28, -x, p);
    state->positionX = state->positionX - (a0->cameraOffset[0] << 6);
    state->positionY = state->positionY - (a0->cameraOffset[1] << 6);
    state->positionZ = state->positionZ - (a0->cameraOffset[2] << 6);
    aimCameraAtTarget(a0, p, p);
    if (state->variantBits & 8) {
        if (state->variantBits & 4)
            state->angleZ = a0->subjectPose->roll;
        else
            state->angleZ = -a0->subjectPose->roll;
    }
    state->elapsedFrames = state->elapsedFrames + 1;
    if (a2 > 0) {
        if (!(state->elapsedFrames < state->durationFrames))
            ret = 1;
    }
    return ret;
}

s32 stepReplayBankOffset(ReplayCameraSubject *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 vec[3];
    s32 x, y;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->phase = 1;
        p->variantBits = gameDisplayState->presentationCount & 15;
        p->durationFrames = n;
        p->f28 = 0;
        /* fall through */
    case 1:
        worldDistance(a0->subjectPose, a0->otherPosition);
        if (p->f28)
            p->f28--;
        x = angleSinTable[a0->subjectPose->roll & 0x3FFF] * 10;
        y = (angleSinTable[a0->subjectPose->pitch & 0x3FFF] * 15 >> 1) - 0x14000;
        vec[2] = -0x50000;
        vec[0] = x;
        vec[1] = y;
        buildReplayTargetOffsetPose(a0, vec, &p->positionX);
        if (p->variantBits & 8) {
            if (p->variantBits & 4)
                p->angleZ = a0->subjectPose->roll;
            else
                p->angleZ = -a0->subjectPose->roll;
        }
        p->elapsedFrames++;
        if (n && p->elapsedFrames >= p->durationFrames)
            ret = 1;
    }
    return ret;
}

s32 stepReplayOffset(ReplayCameraSubject *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 t, x, z;
    s32 vec[3];

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->phase = 1;
        p->variantBits = gameDisplayState->presentationCount & 15;
        if (n > 0)
            p->durationFrames = n;
        else
            p->durationFrames = 60;
    case 1:
        t = 0x1000 - (p->elapsedFrames << 12) / p->durationFrames;
        z = -0x50000;
        t = (angleSinTable[(t * 2 - 0x1000) & 0x3FFF] >> 3) + 0x800;
        x = 0;
        if (p->variantBits & 2) {
            if (p->variantBits & 1)
                x = (t * 15 << 15) >> 12;
            else
                x = -(t * 15 << 15) >> 12;
        }
        vec[0] = x;
        vec[1] = z >> 2;
        vec[2] = z;
        buildReplayTargetOffsetPose(a0, vec, &p->positionX);
        if (p->variantBits & 8) {
            if (p->variantBits & 4)
                p->angleZ = a0->subjectPose->roll;
            else
                p->angleZ = -a0->subjectPose->roll;
        }
        if (p->elapsedFrames < p->durationFrames)
            p->elapsedFrames++;
        if (n > 0 && p->elapsedFrames >= p->durationFrames)
            ret = 1;
    }
    return ret;
}

void smoothReplayPose(CamPose *target, CamPose *out)
{
    int x1 = out->rot.vx;
    int y1 = out->rot.vy;
    int y0 = target->rot.vy;
    int z1 = out->rot.vz;
    int x0 = target->rot.vx;
    int z0 = target->rot.vz;
    int xStep, yStep, zStep;

    if (y1 - y0 < -0x2000) y1 += 0x4000;
    if (y1 - y0 > 0x2000) y1 -= 0x4000;
    if (z1 - z0 < -0x2000) z1 += 0x4000;
    if (z1 - z0 > 0x2000) z1 -= 0x4000;

    xStep = (AXIS_ABS(x1 - x0) + 1) >> 4;
    yStep = (AXIS_ABS(y1 - y0) + 1) >> 3;
    zStep = (AXIS_ABS(z1 - z0) + 1) >> 4;

    if (x1 < x0) x1 += xStep;
    if (x0 < x1) x1 -= xStep;
    if (y1 < y0) y1 += yStep;
    if (y0 < y1) y1 -= yStep;
    if (z1 < z0) z1 += zStep;
    if (z0 < z1) z1 -= zStep;

    /* The final comparisons assign the step itself. */
    if (AXIS_ABS(x1 - x0) < xStep) x1 = xStep;
    if (AXIS_ABS(y1 - y0) < yStep) y1 = yStep;
    if (AXIS_ABS(z1 - z0) < zStep) z1 = zStep;

    out->rot.vx = x1;
    out->rot.vy = y1;
    out->rot.vz = z1;
    out->pos.vx = target->pos.vx;
    out->pos.vy = target->pos.vy;
    out->pos.vz = target->pos.vz;
}

/* What the replay camera reads from the pad each frame. */
typedef struct {
    s32 *p0, *p1, *p2, *p3;
    s32 pressed;
    s32 swap;
    s32 pick;
    s32 time;
} CamInput;

extern u8 replayModeOrder[32];
extern CamMode replayModes[6];
extern CamMode replayTargetModes[2];
extern CamMode replayAltModes[3];
CamMode pairedReplayMode = {stepReplayOffset, 390, 1};
static CamMode *selectedReplayMode;

static inline s32 lesser(s32 a, s32 b) { if (a < b) return a; return b; }

void updateReplayCameraPose(StageCamera *camera)
{
    CamInput input;
    ReplayCameraSubject args;
    CamInput *in;
    s32 done;
    s32 pressed;
    s32 x, y, z;
    s16 rx, ry, rz;
    CamMode *mode;

#ifdef REGION_INTERNATIONAL
    s32 held;

    in = &input;
    pressed = gameDisplayState->input.pressed;
    held = gameDisplayState->input.held;
    if (gameDisplayState->replayCycleMode == 3)
        pressed = held = 0;
    input.p0 = &camera->replayPlayerX;
    input.p2 = &camera->replayPlayerDeltaX;
    input.p1 = &camera->replayTargetX;
    input.p3 = &camera->replayTargetDeltaX;
    input.pressed = (pressed & 0x209B80) != 0;
    input.time = 0x2EE;
    input.pick = -1;
    if (held & 0x209B00)
        input.time = 0;
    if (held & 0x100)
        input.pick = 0;
    if (held & 0x200)
        input.pick = 3;
    if (held & 0x800)
        input.pick = 1;
    if (held & 0x1000)
        input.pick = 2;
    if (held & 0x8000)
        input.pick = 4;
    if (held & 0x200000)
        input.pick = 5;
    if (camera->replayTargetMode != 0 && (gameDisplayState->presentationCount & 0x200))
#else
    input.p0 = &camera->replayPlayerX;
    input.p2 = &camera->replayPlayerDeltaX;
    input.p1 = &camera->replayTargetX;
    input.p3 = &camera->replayTargetDeltaX;
    pressed = gameDisplayState->input.pressed;
    input.time = 0x1C2;
    input.pick = -1;
    input.pressed = (pressed & 0x209B80) != 0;
    in = &input;
    if (gameDisplayState->input.held & 0x209B00)
        input.time = 0;
    if (gameDisplayState->input.held & 0x100)
        input.pick = 0;
    if (gameDisplayState->input.held & 0x200)
        input.pick = 3;
    if (gameDisplayState->input.held & 0x800)
        input.pick = 1;
    if (gameDisplayState->input.held & 0x1000)
        input.pick = 2;
    if (gameDisplayState->input.held & 0x8000)
        input.pick = 4;
    if (gameDisplayState->input.held & 0x200000)
        input.pick = 5;
    if (camera->replayTargetMode != 0 && (gameDisplayState->presentationCount & 0x100))
#endif
        input.swap = 1;
    else
        input.swap = 0;
    if (camera->replayTargetMode == 2)
        input.swap = 0;
    args.cameraOffset = &camera->boomX;
    switch (in->swap) {
    case 0:
        args.subjectPose = (ReplaySubjectPose *)in->p0;
        args.subjectDelta = in->p2;
        args.otherPosition = in->p1;
        break;
    case 1:
        args.subjectPose = (ReplaySubjectPose *)in->p1;
        args.subjectDelta = in->p3;
        args.otherPosition = in->p0;
        break;
    }
    switch (camera->replayPhase) {
    case 0:
        requestCameraDeltaReset(camera);
        x = camera->positionX;
        y = camera->positionY;
        z = camera->positionZ;
        rx = camera->angleX;
        ry = camera->angleY;
        rz = camera->angleZ;
        camera->f160 = 0;
        camera->replayPose.pos.vx = x;
        camera->replayPose.pos.vy = y;
        camera->replayPose.pos.vz = z;
        camera->replayPose.rot.vx = rx;
        camera->replayPose.rot.vy = ry;
        camera->replayPose.rot.vz = rz;
        if (in->pick < 0)
            camera->replayModeIndex = replayModeOrder[camera->replayOrderCursor++ & 0x1F];
        else
            camera->replayModeIndex = in->pick;
        if (~stageScene->flags & 0x10) {
            if (camera->replayTargetMode == 0)
                selectedReplayMode = &replayModes[camera->replayModeIndex % 6];
            else
                selectedReplayMode = &replayTargetModes[camera->replayModeIndex % 2];
        } else {
            if (camera->replayTargetMode == 0)
                selectedReplayMode = &replayAltModes[camera->replayModeIndex % 3];
            else
                selectedReplayMode = &pairedReplayMode;
        }
        camera->replayPhase = 1;
    case 1:
        mode = selectedReplayMode;
        done = mode->step(&args, (ReplayCameraStepState *)&camera->f160, lesser(mode->limit, in->time));
        if (selectedReplayMode->kind == 1) {
            smoothReplayPose(&camera->smoothedReplayPose, &camera->replayPose);
            camera->sourcePose = &camera->replayPose;
        } else {
            camera->sourcePose = &camera->smoothedReplayPose;
        }
        if (done || in->pressed || camera->restartReplayShot) {
            camera->restartReplayShot = 0;
            in->pressed = 0;
            camera->replayPhase = 0;
        }
        break;
    }
    *(CamPose *)&camera->positionX = *(CamPose *)camera->sourcePose;
}

/* The pad word at 0x5E of the game state, still padding in GameDisplayState. */
#define PAD_WORD() (*(u16 *)((char *)gameDisplayState + 0x5E))

void updateCameraPose(StageCamera *camera)
{
    CamPose old;
    s32 mode;
    s32 i;
    s32 pressed;
    s32 n;
    CamPose *pose;
    CamPose *src;

    old.pos.vx = camera->positionX;
    old.pos.vy = camera->positionY;
    old.pos.vz = camera->positionZ;
    old.rot.vx = camera->angleX;
    old.rot.vy = camera->angleY;
    old.rot.vz = camera->angleZ;
    if (AXIS_ABS(camera->lookAngleX) >= 0x31 || AXIS_ABS(camera->lookAngleY) >= 0x31 || AXIS_ABS(camera->lookAngleZ) >= 0x31)
        camera->flagsAndSlot |= CAMERA_LOOK_OFFSET;
    else
        camera->flagsAndSlot &= ~CAMERA_LOOK_OFFSET;
    if (stageScene->flags & 0x40) {
        stageScene->flags &= ~0x40;
        gameDisplayState->input.held &= 0xFFF0FFFF;
        gameDisplayState->input.pressed &= 0xFFF0FFFF;
        gameDisplayState->input.pressedOrRepeat &= 0xFFF0FFFF;
    }
    mode = camera->mode;
    switch (mode) {
    case 1:
        updateCameraLookRotation(camera);
        if (gameDisplayState->input.pressed & 0x4000) {
            setCameraMode(camera, 2, sceneObjectSlots[camera->flagsAndSlot & CAMERA_SLOT_MASK]);
            gameDisplayState->playerCameraChoice = mode;
        }
        break;
    case 2:
        updateCameraBoomAndRotation(camera);
        if (gameDisplayState->input.pressed & 0x4000) {
            setCameraMode(camera, 1, sceneObjectSlots[0]);
            gameDisplayState->playerCameraChoice = 0;
        }
        break;
    case 0x400:
        updateCameraLookRotation(camera);
        break;
    case 0x800:
        updateTargetTrackingCamera(camera, camera->trackingSlot);
        pressed = gameDisplayState->input.pressed & 0x60F800;
        if (~gameDisplayState->flags & 0x20000000) {
            camera->modeFrame++;
            if (camera->modeFrame >= 0xB5 || pressed) {
                n = 1;
                if (gameDisplayState->playerCameraChoice != 0)
                    n = 2;
                setCameraMode(camera, n, sceneObjectSlots[0]);
                setStageHudVisible(1);
            }
        }
        break;
    case 0x200:
        updateReplayCameraPose(camera);
#ifdef REGION_INTERNATIONAL
        if (gameDisplayState->replayCycleMode != 3)
            applyCameraInput(camera);
#else
        applyCameraInput(camera);
#endif
        if (gameDisplayState->replayCycleMode == 0)
            camera->flagsAndSlot |= CAMERA_CORRECT_POSITION;
        break;
    case 4:
        updateOscillatingCameraBoom(camera);
        break;
    case 0x10:
        stepReverseYawCrashOrbit(camera);
        break;
    case 0x20:
        stepRollDampedCrashOrbit(camera);
        break;
    case 0x40:
        stepCrashPullback(camera);
        break;
    case 0x100:
        stepSiteCameraSweep(camera);
        break;
    case 0x80:
    case 0x1000:
    case 0x2000:
        break;
    case 0x40000000:
        moveFreeCameraFromPad((TargetSite *)&camera->positionX, (TargetSite *)((char *)camera + 0x64),
                              (VECTOR *)((char *)camera + 0x54), PAD_WORD());
        if (gameDisplayState->input.pressed & 0x4000) {
            for (i = (camera->flagsAndSlot & CAMERA_SLOT_MASK) + 1; i < 0x40; i++) {
                if (!(~sceneObjectSlots[i]->flags & 0x4000)) {
                    setCameraMode(camera, 0x20000000, sceneObjectSlots[i]);
                    break;
                }
            }
        }
        break;
    case 0x20000000:
        if (PAD_WORD() & 0x8000)
            adjustCameraOrbitFromPad(camera, PAD_WORD());
        else
            updateCameraBoomAndRotation(camera);
        if (gameDisplayState->input.pressed & 0x4000) {
            for (mode = (camera->flagsAndSlot & CAMERA_SLOT_MASK) + 1; mode < 0x40; mode++) {
                if (!(~sceneObjectSlots[mode]->flags & 0x4000)) {
                    setCameraMode(camera, camera->mode, sceneObjectSlots[mode]);
                    break;
                }
            }
            if (mode == 0x40) {
                setCameraMode(camera, 1, sceneObjectSlots[0]);
                setStageHudVisible(1);
            }
        }
        break;
    }
    if (camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE) {
        pose = (CamPose *)&camera->positionX;
        src = camera->sourcePose;
        pose->pos.vx = src->pos.vx;
        pose->pos.vy = src->pos.vy;
        pose->pos.vz = src->pos.vz;
        pose->pos.vx += camera->positionOffsetX;
        pose->pos.vy += camera->positionOffsetY;
        pose->pos.vz += camera->positionOffsetZ;
        pose->rot.vx = src->rot.vx;
        pose->rot.vy = src->rot.vy;
        pose->rot.vz = src->rot.vz;
        pose->rot.vx += camera->angleOffsetX;
        pose->rot.vy += camera->angleOffsetY;
        pose->rot.vz += camera->angleOffsetZ;
        if (pose->rot.vx > 0x1000) {
            pose->rot.vx = 0x2000 - pose->rot.vx;
            pose->rot.vy += 0x2000;
            pose->rot.vz += 0x2000;
        }
        if (pose->rot.vx < -0x1000) {
            pose->rot.vx = -0x2000 - pose->rot.vx;
            pose->rot.vy += 0x2000;
            pose->rot.vz += 0x2000;
        }
        if (pose->rot.vy >= 0x2000)
            pose->rot.vy -= 0x4000;
        if (pose->rot.vy < -0x2000)
            pose->rot.vy += 0x4000;
        if (pose->rot.vz >= 0x2000)
            pose->rot.vz -= 0x4000;
        if (pose->rot.vz < -0x2000)
            pose->rot.vz += 0x4000;
    }
    if ((camera->flagsAndSlot & CAMERA_CORRECT_POSITION) && (~camera->flagsAndSlot & CAMERA_DEFER_CORRECTION)) {
        camera->flagsAndSlot &= ~CAMERA_CORRECT_POSITION;
        if (~stageScene->flags & 0x10)
            camera->positionY += terrainHeightCorrection(&camera->positionX);
        else
            clampCameraPosition(camera->positionMin, camera->positionMax, &camera->positionX);
    }
    if (~camera->flagsAndSlot & CAMERA_RESET_DELTA) {
        camera->delta.pos.vx = camera->positionX - old.pos.vx;
        camera->delta.pos.vy = camera->positionY - old.pos.vy;
        camera->delta.pos.vz = camera->positionZ - old.pos.vz;
        camera->delta.rot.vx = camera->angleX - old.rot.vx;
        camera->delta.rot.vy = camera->angleY - old.rot.vy;
        camera->delta.rot.vz = camera->angleZ - old.rot.vz;
    } else {
        camera->flagsAndSlot &= ~CAMERA_RESET_DELTA;
        camera->delta.pos.vx = 0;
        camera->delta.pos.vy = 0;
        camera->delta.pos.vz = 0;
        camera->delta.rot.vx = 0;
        camera->delta.rot.vy = 0;
        camera->delta.rot.vz = 0;
    }
    if (gameDisplayState->flags & 1)
        queueCameraDebugValues((char *)camera);
}
