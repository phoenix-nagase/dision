#include "ace3/flight_replay.h"

void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v);

void moveFreeCameraFromPad(TargetSite *cam, TargetSite *step, VECTOR *move, s32 buttons)
{
    SVECTOR rot;
    VECTOR mov;
    s32 shift;
    SVECTOR *camRot;

    memset(&rot, 0, sizeof(rot));
    memset(&mov, 0, sizeof(mov));
    shift = (buttons << 1) & 4;
    if (buttons & 0x10)
        rot.vx -= 0x40;
    if (buttons & 0x40)
        rot.vx += 0x40;
    if (buttons & 0x20)
        rot.vz += 0x40;
    if (buttons & 0x80)
        rot.vz -= 0x40;
    if (buttons & 0x200)
        rot.vy += 0x40;
    if (buttons & 0x100)
        rot.vy -= 0x40;
    if ((buttons & 0x14) == 0x14)
        rot.vx += 0x3C;
    if ((buttons & 0x44) == 0x44)
        rot.vx -= 0x3C;
    if ((buttons & 0x24) == 0x24)
        rot.vz -= 0x3C;
    if ((buttons & 0x84) == 0x84)
        rot.vz += 0x3C;
    if ((buttons & 0x204) == 0x204)
        rot.vy -= 0x3C;
    if ((buttons & 0x104) == 0x104)
        rot.vy += 0x3C;
    rot.vx <<= shift;
    rot.vy <<= shift;
    rot.vz <<= shift;
    if (buttons & 0x1000)
        mov.vz += 0x40000;
    if (buttons & 0x4000)
        mov.vz -= 0x40000;
    if (buttons & 0x8000)
        mov.vx -= 0x40000;
    if (buttons & 0x2000)
        mov.vx += 0x40000;
    if (buttons & 0x400)
        mov.vy -= 0x40000;
    if (buttons & 0x800)
        mov.vy += 0x40000;
    if ((buttons & 0x1004) == 0x1004)
        mov.vz -= 0x3F000;
    if ((buttons & 0x4004) == 0x4004)
        mov.vz += 0x3F000;
    if ((buttons & 0x8004) == 0x8004)
        mov.vx += 0x3F000;
    if ((buttons & 0x2004) == 0x2004)
        mov.vx -= 0x3F000;
    if ((buttons & 0x404) == 0x404)
        mov.vy += 0x3F000;
    if ((buttons & 0x804) == 0x804)
        mov.vy -= 0x3F000;
    camRot = &cam->rotation;
    mov.vx <<= shift;
    mov.vy <<= shift;
    mov.vz <<= shift;
    step->position = mov;
    step->rotation = rot;
    applyOrientationDelta(camRot, &step->rotation);
    rotateVectorByAngles(&step->position, camRot, move);
    if ((buttons & 0xC00) == 0xC00) {
        cam->rotation.vx = -0x1000;
        cam->rotation.vy = 0;
        cam->rotation.vz = 0;
    }
    if ((buttons & 6) == 6) {
        cam->rotation.vx = 0;
        cam->rotation.vy = 0;
        cam->rotation.vz = 0;
    }
    cam->position.vx += move->vx;
    cam->position.vy += move->vy;
    cam->position.vz += move->vz;
}

void queueCameraDebugValues(char *arg)
{
    int x;

    x = queueText(0xE6, 0xB4, cameraDebugLabel) + 0xC;
    queueHex(x, 0xB4, ((StageCamera *)arg)->flagsAndSlot, 8);
    queueHex(x, 0xBA, ((StageCamera *)arg)->mode, 8);
    queueDecimal(x, 0xC0, ((StageCamera *)arg)->positionX >> 12, 0x207);
    queueDecimal(x, 0xC6, ((StageCamera *)arg)->positionY >> 12, 0x207);
    queueDecimal(x, 0xCC, ((StageCamera *)arg)->positionZ >> 12, 0x207);
    queueDecimal(x, 0xD2, ((StageCamera *)arg)->angleX, 0x207);
    queueDecimal(x, 0xD8, ((StageCamera *)arg)->angleY, 0x207);
    queueDecimal(x, 0xDE, ((StageCamera *)arg)->angleZ, 0x207);
}

void adjustCameraOrbitFromPad(StageCamera *p, int flags)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and the speed term share one variable; a pointer local set once is loaded after the angles, and apart the subtractions move ahead of the orbitDistance load */
    s32 tx, ty, tz;
    u16 t;
    s32 dx, dy, dz;

    if (flags & 0x40) {
        if (p->orbitAngleX < 0x1000) {
            p->orbitAngleX += 0x80;
        }
    }
    if (flags & 0x10) {
        if (p->orbitAngleX >= -0xFFF) {
            p->orbitAngleX -= 0x80;
        }
    }
    if (flags & 0x80) {
        t = p->orbitAngleY;
        p->orbitAngleY = t - 0x80;
        if (p->orbitAngleY < -0x2000) {
            p->orbitAngleY = t + 0x3F80;
        }
    }
    if (flags & 0x20) {
        t = p->orbitAngleY;
        p->orbitAngleY = t + 0x80;
        if (p->orbitAngleY > 0x2000) {
            p->orbitAngleY = t - 0x3F80;
        }
    }
    if (flags & 0x400) {
        if (p->orbitDistance <= 0x31FFFF) {
            p->orbitDistance += 0xA000;
        }
    }
    if (flags & 0x800) {
        if (p->orbitDistance > 0) {
            p->orbitDistance -= 0xA000;
        }
    }
    q = (s32)p->sourcePose;
    dx = p->orbitAngleX;
    dy = p->orbitAngleY;
    dz = p->orbitAngleZ;
    tx = ((TargetSite *)q)->rotation.vx;
    ty = ((TargetSite *)q)->rotation.vy;
    tz = ((TargetSite *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    q = -p->orbitDistance >> 7;
    dx -= tx;
    dy -= ty;
    dz -= tz;
    in.vz = q;
    buildYxzRotationQ12((SVECTOR *)&p->orbitAngleX, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 7;
    p->positionOffsetY = o.vy << 7;
    p->positionOffsetZ = o.vz << 7;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void setCameraScale(StageCamera *view, int scale)
{
    view->projectionScale = (short)scale;
    SetGeomScreen(scale);
    setDepthCueRange(view->depthCueNear, view->depthCueFar, scale);
}

int setCameraRange(StageCamera *view, int lower, int upper, int scale, s16 *thresholds)
{
    if (upper < lower)
        return 0;

    if (lower < 1000)
        lower = 1000;
    if (lower >= 31768)
        lower = 31767;

    if (upper < 1000)
        upper = 1000;
    if (upper >= 31768)
        upper = 31767;

    buildRangeThresholds(lower, upper, thresholds);

    view->depthCueNear = lower;
    view->depthCueFar = upper;

    if (scale == 0)
        scale = view->projectionScale;

    setCameraScale(view, scale);
    return 1;
}

void requestCameraDeltaReset(StageCamera *camera)
{
    camera->flagsAndSlot |= CAMERA_RESET_DELTA;
}

void initCamera(StageCamera *camera, s32 projectionScale, s32 depthCueNear, s32 depthCueFar, SVECTOR *boom)
{
    camera->flagsAndSlot = 0;
    camera->projectionScale = projectionScale;
    camera->hiddenObjectSlot = 0;
    camera->sourceObjectSlot = 0;
    camera->viewportLeft = -0xA0;
    camera->viewportTop = -RENDER_CENTER_Y;
    camera->screenWidth = 0x140;
    camera->screenHeight = RENDER_HEIGHT;
    camera->depthCueNear = depthCueNear;
    camera->depthCueFar = depthCueFar;
    camera->boomX = boom->vx << 6;
    camera->boomY = boom->vy << 6;
    camera->boomZ = boom->vz << 6;
    camera->positionX = 0;
    camera->positionY = 0xFFB50000;
    camera->positionZ = 0;
    camera->angleX = 0;
    camera->angleY = 0;
    camera->angleZ = 0;
    camera->lookAngleX = 0;
    camera->lookAngleY = 0;
    camera->lookAngleZ = 0;
    camera->cameraTargetSlot = -1;
    camera->trackingSlot = -1;
    camera->replayModeIndex = 0;
    camera->replayOrderCursor = 0;
    camera->replayPlayerAngleX = 0;
    camera->replayPlayerAngleY = 0;
    camera->replayPlayerAngleZ = 0;
    camera->replayPlayerX = 0;
    camera->replayPlayerY = 0;
    camera->replayPlayerZ = 0;
    camera->replayTargetAngleX = 0;
    camera->replayTargetAngleY = 0;
    camera->replayTargetAngleZ = 0;
    camera->replayTargetX = 0;
    camera->replayTargetY = 0;
    camera->replayTargetZ = 0;
    camera->replayPlayerDeltaX = 0;
    camera->replayPlayerDeltaY = 0;
    camera->replayPlayerDeltaZ = 0;
    camera->replayTargetDeltaX = 0;
    camera->replayTargetDeltaY = 0;
    camera->replayTargetDeltaZ = 0;
    camera->replayTargetMode = 0;
    camera->restartReplayShot = 0;
    if (gameDisplayState->playerCameraChoice != 0) {
        camera->mode = 2;
    } else {
        camera->mode = 1;
    }
    setCameraMode(camera, camera->mode, sceneObjectSlots[camera->sourceObjectSlot]);
}

void getCameraTargetAngles(s32 *a0, s32 n, short *out)
{
    SceneObject *p;

    if (n > 0 && ((p = sceneObjectSlots[n])->flags & 0x4000)) {
        getTargetAnglesWithRoll(a0, &p->position, out);
        out[2] = 0;
    } else {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    }
}

/* The distance between two values, each side written out as the game has it (no abs). */
#define ADIFF(a, b) ((a) - (b) < 0 ? (b) - (a) : (a) - (b))

void updateCameraLookRotation(StageCamera *camera)
{
    SVECTOR r;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;
    s32 n;

    if (gameDisplayState->input.held & 0x2000) {
        n = camera->cameraTargetSlot;
    } else {
        n = -1;
    }
    getCameraTargetAngles((camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE)
                              ? (s32 *)camera->sourcePose : &camera->positionX,
                          n, (short *)&r);
    dx = r.vx;
    dy = r.vy;
    dz = r.vz;
    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (camera->lookAngleY - dy < -0x2000) {
        camera->lookAngleY += 0x4000;
    }
    if (camera->lookAngleY - dy > 0x2000) {
        camera->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        camera->lookAngleX = dx;
        camera->lookAngleY = dy;
        camera->lookAngleZ = dz;
        requestCameraDeltaReset(camera);
    } else {
        sx = (ADIFF(camera->lookAngleX, dx) >> 2) + 2;
        sy = (ADIFF(camera->lookAngleY, dy) >> 2) + 2;
        sz = (ADIFF(camera->lookAngleZ, dz) >> 2) + 2;
        if (camera->lookAngleX < dx) {
            camera->lookAngleX += sx;
        }
        if (dx < camera->lookAngleX) {
            camera->lookAngleX -= sx;
        }
        if (camera->lookAngleY < dy) {
            camera->lookAngleY += sy;
        }
        if (dy < camera->lookAngleY) {
            camera->lookAngleY -= sy;
        }
        if (camera->lookAngleZ < dz) {
            camera->lookAngleZ += sz;
        }
        if (dz < camera->lookAngleZ) {
            camera->lookAngleZ -= sz;
        }
        if (ADIFF(camera->lookAngleX, dx) < sx) {
            camera->lookAngleX = dx;
        }
        if (ADIFF(camera->lookAngleY, dy) < sy) {
            camera->lookAngleY = dy;
        }
        if (ADIFF(camera->lookAngleZ, dz) < sz) {
            camera->lookAngleZ = dz;
        }
    }
    rot = (SVECTOR *)&camera->lookAngleX;
    if (camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE) {
        composeOrientationDelta((SVECTOR *)((char *)camera->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&camera->angleX, rot, &r);
        dx = r.vx - camera->angleX;
        dy = r.vy - camera->angleY;
        dz = r.vz - camera->angleZ;
    }
    camera->angleOffsetX = dx;
    camera->angleOffsetY = dy;
    camera->angleOffsetZ = dz;
}

void updateCameraBoomAndRotation(StageCamera *camera)
{
    SVECTOR r;
    VECTOR out;
    MATRIX m1;
    MATRIX m2;
    MATRIX *pm1;
    MATRIX *pm2;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;
    s32 n;

    if (gameDisplayState->input.held & 0x2000) {
        n = camera->cameraTargetSlot;
    } else {
        n = -1;
    }
    getCameraTargetAngles((camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE)
                              ? (s32 *)camera->sourcePose : &camera->positionX,
                          n, (short *)&r);
    dx = r.vx;
    dy = r.vy;
    dz = r.vz;
    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (camera->lookAngleY - dy < -0x2000) {
        camera->lookAngleY += 0x4000;
    }
    if (camera->lookAngleY - dy > 0x2000) {
        camera->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        camera->lookAngleX = dx;
        camera->lookAngleY = dy;
        camera->lookAngleZ = dz;
        requestCameraDeltaReset(camera);
    } else {
        sx = (ADIFF(camera->lookAngleX, dx) + 2) >> 2;
        sy = (ADIFF(camera->lookAngleY, dy) + 2) >> 2;
        sz = (ADIFF(camera->lookAngleZ, dz) + 2) >> 2;
        if (camera->lookAngleX < dx) {
            camera->lookAngleX += sx;
        }
        if (dx < camera->lookAngleX) {
            camera->lookAngleX -= sx;
        }
        if (camera->lookAngleY < dy) {
            camera->lookAngleY += sy;
        }
        if (dy < camera->lookAngleY) {
            camera->lookAngleY -= sy;
        }
        if (camera->lookAngleZ < dz) {
            camera->lookAngleZ += sz;
        }
        if (dz < camera->lookAngleZ) {
            camera->lookAngleZ -= sz;
        }
        if (ADIFF(camera->lookAngleX, dx) < sx) {
            camera->lookAngleX = dx;
        }
        if (ADIFF(camera->lookAngleY, dy) < sy) {
            camera->lookAngleY = dy;
        }
        if (ADIFF(camera->lookAngleZ, dz) < sz) {
            camera->lookAngleZ = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)camera->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&camera->lookAngleX;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&camera->boomX);
    gte_rtv0();
    gte_stlvnl(&out);
    camera->positionOffsetX = out.vx << 6;
    camera->positionOffsetY = out.vy << 6;
    camera->positionOffsetZ = out.vz << 6;
    if (camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE) {
        composeOrientationDelta((SVECTOR *)((char *)camera->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&camera->angleX, rot, &r);
        dx = r.vx - camera->angleX;
        dy = r.vy - camera->angleY;
        dz = r.vz - camera->angleZ;
    }
    camera->angleOffsetX = dx;
    camera->angleOffsetY = dy;
    camera->angleOffsetZ = dz;
}

void updateTargetTrackingCamera(StageCamera *camera, s32 targetSlot)
{
    SVECTOR r;
    VECTOR out;
    MATRIX m1;
    MATRIX m2;
    MATRIX *pm1;
    MATRIX *pm2;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;

    getCameraTargetAngles((camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE)
                              ? (s32 *)camera->sourcePose : &camera->positionX,
                          targetSlot, (short *)&r);
    dx = r.vx;
    dy = r.vy;
    dz = r.vz;
    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (camera->lookAngleY - dy < -0x2000) {
        camera->lookAngleY += 0x4000;
    }
    if (camera->lookAngleY - dy > 0x2000) {
        camera->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        camera->lookAngleX = dx;
        camera->lookAngleY = dy;
        camera->lookAngleZ = dz;
        requestCameraDeltaReset(camera);
    } else {
        sx = (ADIFF(camera->lookAngleX, dx) + 2) >> 2;
        sy = (ADIFF(camera->lookAngleY, dy) + 2) >> 2;
        sz = (ADIFF(camera->lookAngleZ, dz) + 2) >> 2;
        if (camera->lookAngleX < dx) {
            camera->lookAngleX += sx;
        }
        if (dx < camera->lookAngleX) {
            camera->lookAngleX -= sx;
        }
        if (camera->lookAngleY < dy) {
            camera->lookAngleY += sy;
        }
        if (dy < camera->lookAngleY) {
            camera->lookAngleY -= sy;
        }
        if (camera->lookAngleZ < dz) {
            camera->lookAngleZ += sz;
        }
        if (dz < camera->lookAngleZ) {
            camera->lookAngleZ -= sz;
        }
        if (ADIFF(camera->lookAngleX, dx) < sx) {
            camera->lookAngleX = dx;
        }
        if (ADIFF(camera->lookAngleY, dy) < sy) {
            camera->lookAngleY = dy;
        }
        if (ADIFF(camera->lookAngleZ, dz) < sz) {
            camera->lookAngleZ = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)camera->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&camera->lookAngleX;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&camera->boomX);
    gte_rtv0();
    gte_stlvnl(&out);
    camera->positionOffsetX = out.vx << 6;
    camera->positionOffsetY = out.vy << 6;
    camera->positionOffsetZ = out.vz << 6;
    if (camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE) {
        composeOrientationDelta((SVECTOR *)((char *)camera->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&camera->angleX, rot, &r);
        dx = r.vx - camera->angleX;
        dy = r.vy - camera->angleY;
        dz = r.vz - camera->angleZ;
    }
    camera->angleOffsetX = dx;
    camera->angleOffsetY = dy;
    camera->angleOffsetZ = dz;
}

void applyCameraInput(StageCamera *camera)
{
    int dx = 0, dy = 0, dz = 0;
    int f, b, sx, sy, sz;

    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (camera->lookAngleY - dy < -0x2000) {
        camera->lookAngleY += 0x4000;
    }
    if (camera->lookAngleY - dy > 0x2000) {
        camera->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        camera->lookAngleX = dx;
        camera->lookAngleY = dy;
        camera->lookAngleZ = dz;
        requestCameraDeltaReset(camera);
    } else {
        sx = (ADIFF(camera->lookAngleX, dx) + 2) >> 2;
        sy = (ADIFF(camera->lookAngleY, dy) + 2) >> 2;
        sz = (ADIFF(camera->lookAngleZ, dz) + 2) >> 2;
        if (camera->lookAngleX < dx) {
            camera->lookAngleX += sx;
        }
        if (dx < camera->lookAngleX) {
            camera->lookAngleX -= sx;
        }
        if (camera->lookAngleY < dy) {
            camera->lookAngleY += sy;
        }
        if (dy < camera->lookAngleY) {
            camera->lookAngleY -= sy;
        }
        if (camera->lookAngleZ < dz) {
            camera->lookAngleZ += sz;
        }
        if (dz < camera->lookAngleZ) {
            camera->lookAngleZ -= sz;
        }
        if (ADIFF(camera->lookAngleX, dx) < sx) {
            camera->lookAngleX = dx;
        }
        if (ADIFF(camera->lookAngleY, dy) < sy) {
            camera->lookAngleY = dy;
        }
        if (ADIFF(camera->lookAngleZ, dz) < sz) {
            camera->lookAngleZ = dz;
        }
    }
    composeOrientationDelta((SVECTOR *)&camera->angleX, (SVECTOR *)&camera->lookAngleX, (SVECTOR *)&camera->angleX);
}

void updateOscillatingCameraBoom(StageCamera *camera)
{
    SVECTOR r;
    VECTOR out;
    MATRIX m1;
    MATRIX m2;
    SVECTOR v;
    MATRIX *pm1;
    MATRIX *pm2;
    SVECTOR *rot;
    s32 x;
    s32 dx, dy, dz;
    s32 sx, sy, sz;

    x = stageScene->sceneTicks << 6;
    camera->lookAngleZ = 0;
    x = ((u16 *)angleSinTable)[x & 0xFC0];
    dy = 0x1000 - ((s16)x >> 2);
    dx = -dy;
    dy *= 2;
    camera->lookAngleX = dx;
    camera->lookAngleY = dy;
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)camera->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&camera->lookAngleX;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    sx = camera->boomX;
    sy = camera->boomY;
    sz = camera->boomZ;
    v.vx = sx;
    v.vy = sy;
    v.vz = sz;
    gte_SetRotMatrix(pm1);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    camera->positionOffsetX = out.vx << 6;
    camera->positionOffsetY = out.vy << 6;
    camera->positionOffsetZ = out.vz << 6;
    if (camera->flagsAndSlot & CAMERA_USE_SOURCE_POSE) {
        composeOrientationDelta((SVECTOR *)((char *)camera->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)camera->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&camera->angleX, rot, &r);
        dx = r.vx - camera->angleX;
        dy = r.vy - camera->angleY;
        dz = r.vz - camera->angleZ;
    }
    camera->angleOffsetX = dx;
    camera->angleOffsetY = dy;
    camera->angleOffsetZ = dz;
}

void stepReverseYawCrashOrbit(StageCamera *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the orbitDistance load */
    s32 a;
    u16 t;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->modeFrame << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->modeFrame == 0) {
        p->orbitDistance = -p->boomZ << 6;
        t = p->angleY;
        p->orbitAngleY = t + 0x2000;
        if (p->orbitAngleY < -0x2000) {
            p->orbitAngleY = t + 0x6000;
        }
        if (p->orbitAngleY > 0x2000) {
            p->orbitAngleY -= 0x4000;
        }
    }
    if (p->orbitDistance <= 0xAEFFFF) {
        p->orbitDistance += a * 10 / 4096 * 4096;
    }
    if (p->orbitAngleX >= -0x7FF) {
        p->orbitAngleX -= a / 128;
    }
    p->orbitAngleY += a / 128;
    if (p->orbitAngleY > 0x2000) {
        p->orbitAngleY -= 0x4000;
    }
    n = p->modeFrame;
    q = (s32)p->sourcePose;
    dx = p->orbitAngleX;
    dy = p->orbitAngleY;
    dz = p->orbitAngleZ;
    p->modeFrame = n + 1;
    tx = ((TargetSite *)q)->rotation.vx;
    ty = ((TargetSite *)q)->rotation.vy;
    q = ((TargetSite *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->orbitDistance >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->orbitAngleX, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void stepRollDampedCrashOrbit(StageCamera *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the orbitDistance load */
    s32 a;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->modeFrame << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->modeFrame == 0) {
        p->orbitDistance = 0x190000 - (p->boomZ << 6);
        p->orbitAngleY = p->angleY;
        p->orbitAngleZ = p->angleZ;
    }
    if (p->orbitDistance <= 0xAEFFFF) {
        p->orbitDistance += a * 20 / 4096 * 4096;
    }
    if (p->orbitAngleX >= -0x7FF) {
        p->orbitAngleX -= a / 128;
    }
    if (p->orbitAngleZ > 0x10) {
        p->orbitAngleZ -= 0x10;
    }
    if (p->orbitAngleZ < -0x10) {
        p->orbitAngleZ += 0x10;
    }
    if (abs(p->orbitAngleZ) < 0x10) {
        p->orbitAngleZ = 0;
    }
    p->orbitAngleY += a / 128;
    if (p->orbitAngleY > 0x2000) {
        p->orbitAngleY -= 0x4000;
    }
    n = p->modeFrame;
    q = (s32)p->sourcePose;
    dx = p->orbitAngleX;
    dy = p->orbitAngleY;
    dz = p->orbitAngleZ;
    p->modeFrame = n + 1;
    tx = ((TargetSite *)q)->rotation.vx;
    ty = ((TargetSite *)q)->rotation.vy;
    q = ((TargetSite *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->orbitDistance >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->orbitAngleX, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void stepCrashPullback(StageCamera *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the orbitDistance load */
    s32 a;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->modeFrame << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->modeFrame == 0) {
        p->orbitDistance = 0x190000 - (p->boomZ << 6);
        p->orbitAngleY = p->angleY;
        p->orbitAngleZ = p->angleZ;
    }
    if (p->orbitDistance <= 0x3E7FFF) {
        p->orbitDistance += a * 10 / 4096 * 4096;
    }
    if (p->orbitAngleZ > 0x10) {
        p->orbitAngleZ -= 0x10;
    }
    if (p->orbitAngleZ < -0x10) {
        p->orbitAngleZ += 0x10;
    }
    if (abs(p->orbitAngleZ) < 0x10) {
        p->orbitAngleZ = 0;
    }
    n = p->modeFrame;
    q = (s32)p->sourcePose;
    dx = p->orbitAngleX;
    dy = p->orbitAngleY;
    dz = p->orbitAngleZ;
    p->modeFrame = n + 1;
    tx = ((TargetSite *)q)->rotation.vx;
    ty = ((TargetSite *)q)->rotation.vy;
    q = ((TargetSite *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->orbitDistance >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->orbitAngleX, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void stepSiteCameraSweep(StageCamera *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the orbitDistance load */
    s32 a;
    s32 b;
    s32 v;
    s16 h;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->modeFrame << 5;
    if (a > 0x1000) {
        a = 0x1000;
    }
    v = -(rsin(a >> 1) << 9);
    b = a >> 2;
    a = v / 4096;
    a -= 0xE00;
    b = 0x2000 - (rsin(b) << 1);
    p->orbitAngleX = a;
    h = ((TargetSite *)p->sourcePose)->rotation.vy + b;
    p->orbitAngleY = h;
    if (h < -0x2000) {
        p->orbitAngleY = h + 0x4000;
    }
    if (p->orbitAngleY > 0x2000) {
        p->orbitAngleY -= 0x4000;
    }
    n = p->boomZ;
    dx = p->orbitAngleX;
    dy = p->orbitAngleY;
    dz = p->orbitAngleZ;
    n = (-n << 10) - (b << 9);
    p->orbitDistance = n;
    n = p->modeFrame;
    q = (s32)p->sourcePose;
    p->modeFrame = n + 1;
    tx = ((TargetSite *)q)->rotation.vx;
    ty = ((TargetSite *)q)->rotation.vy;
    q = ((TargetSite *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->orbitDistance >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->orbitAngleX, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void setCameraMode(StageCamera *camera, s32 modeFlags, SceneObject *sourceObject)
{
    s32 sel = -1;
    s32 idx = -1;

    requestCameraDeltaReset(camera);
    if (modeFlags & 0x401) {
        sel = sourceObject->flags & CAMERA_SLOT_MASK;
    }
    if (modeFlags & 0xDFF) {
        camera->flagsAndSlot &= ~CAMERA_SLOT_MASK;
        camera->flagsAndSlot |= (sourceObject->flags & CAMERA_SLOT_MASK) | CAMERA_USE_SOURCE_POSE;
        camera->sourceObjectSlot = sourceObject->flags & CAMERA_SLOT_MASK;
        camera->sourcePose = &sourceObject->position;
        camera->positionOffsetX = 0;
        camera->positionOffsetY = 0;
        camera->positionOffsetZ = 0;
        camera->angleOffsetX = 0;
        camera->angleOffsetY = 0;
        camera->angleOffsetZ = 0;
        idx = sourceObject->flags & CAMERA_SLOT_MASK;
        camera->sourceObjectSlot = idx;
        camera->hiddenObjectSlot = sel;
    } else {
        camera->hiddenObjectSlot = idx;
        camera->flagsAndSlot &= ~CAMERA_USE_SOURCE_POSE;
    }
    camera->mode = modeFlags;
    camera->modeFrame = 0;
    camera->replayPhase = 0;
    camera->orbitAngleX = 0;
    camera->orbitAngleY = 0;
    camera->orbitAngleZ = 0;
    camera->fDC = 0;
    camera->fE0 = 0;
    camera->orbitDistance = 0;
}

void setPlayerCameraMode(int playerCameraChoice)
{
    StageCamera *temp;
    int flag;

    temp = stageScene->activeCamera;
    flag = temp->mode;
    if (!(flag & 0x800)) {
        int mode = 1;
        if (playerCameraChoice)
            mode = 2;
        setCameraMode(temp, mode, sceneObjectSlots[0]);
        setStageHudVisible(1);
    }
}

void restorePlayerCameraMode(void)
{
    setPlayerCameraMode(gameDisplayState->playerCameraChoice);
}

const CameraModeTable cameraPresetModes = {{16, 32, 64}};

void setCrashCameraPreset(s32 presetIndex)
{
    CameraModeTable local = cameraPresetModes;

    setCameraMode(stageScene->activeCamera, local.modes[presetIndex], *sceneObjectSlots);
    setStageHudVisible(0);
}

void setSiteDecelerationCamera(s32 hideHud)
{
    s32 n;
    s32 a;

    if (hideHud != 0) {
        n = 0x100;
        a = 0;
    } else {
        n = 0x80;
        a = 1;
    }
    setStageHudVisible(a);
    setCameraMode(stageScene->activeCamera, n, *sceneObjectSlots);
}

void setInitialFlightCamera(s32 flightFlags)
{
    s32 mode;

    flightFlags &= 0x6300;
    if (flightFlags != 0) {
        mode = 0x400;
    } else {
        if (gameDisplayState->playerCameraChoice != 0) {
            mode = 2;
        } else {
            mode = 1;
        }
    }

    setCameraMode(stageScene->activeCamera, mode, sceneObjectSlots[0]);
    setStageHudVisible(1);
}

void setReplayCameraMode(void) {
    setCameraMode(stageScene->activeCamera, 0x200, *sceneObjectSlots);
    setStageHudVisible(0);
}
