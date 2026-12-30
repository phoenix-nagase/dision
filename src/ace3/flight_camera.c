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

void requestCameraDeltaReset(StageCamera *arg0)
{
    arg0->flagsAndSlot |= 0x400;
}

void initCamera(StageCamera *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4)
{
    arg0->flagsAndSlot = 0;
    arg0->projectionScale = arg1;
    arg0->hiddenObjectSlot = 0;
    arg0->sourceObjectSlot = 0;
    arg0->viewportLeft = -0xA0;
    arg0->viewportTop = -RENDER_CENTER_Y;
    arg0->screenWidth = 0x140;
    arg0->screenHeight = RENDER_HEIGHT;
    arg0->depthCueNear = arg2;
    arg0->depthCueFar = arg3;
    arg0->boomX = arg4->vx << 6;
    arg0->boomY = arg4->vy << 6;
    arg0->boomZ = arg4->vz << 6;
    arg0->positionX = 0;
    arg0->positionY = 0xFFB50000;
    arg0->positionZ = 0;
    arg0->angleX = 0;
    arg0->angleY = 0;
    arg0->angleZ = 0;
    arg0->lookAngleX = 0;
    arg0->lookAngleY = 0;
    arg0->lookAngleZ = 0;
    arg0->cameraTargetSlot = -1;
    arg0->trackingSlot = -1;
    arg0->replayModeIndex = 0;
    arg0->replayOrderCursor = 0;
    arg0->replayPlayerAngleX = 0;
    arg0->replayPlayerAngleY = 0;
    arg0->replayPlayerAngleZ = 0;
    arg0->replayPlayerX = 0;
    arg0->replayPlayerY = 0;
    arg0->replayPlayerZ = 0;
    arg0->replayTargetAngleX = 0;
    arg0->replayTargetAngleY = 0;
    arg0->replayTargetAngleZ = 0;
    arg0->replayTargetX = 0;
    arg0->replayTargetY = 0;
    arg0->replayTargetZ = 0;
    arg0->replayPlayerDeltaX = 0;
    arg0->replayPlayerDeltaY = 0;
    arg0->replayPlayerDeltaZ = 0;
    arg0->replayTargetDeltaX = 0;
    arg0->replayTargetDeltaY = 0;
    arg0->replayTargetDeltaZ = 0;
    arg0->replayTargetMode = 0;
    arg0->restartReplayShot = 0;
    if (gameDisplayState->playerCameraChoice != 0) {
        arg0->mode = 2;
    } else {
        arg0->mode = 1;
    }
    setCameraMode(arg0, arg0->mode, sceneObjectSlots[arg0->sourceObjectSlot]);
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

void updateCameraLookRotation(StageCamera *arg0)
{
    SVECTOR r;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;
    s32 n;

    if (gameDisplayState->input.held & 0x2000) {
        n = arg0->cameraTargetSlot;
    } else {
        n = -1;
    }
    getCameraTargetAngles((arg0->flagsAndSlot & 0x100) ? (s32 *)arg0->sourcePose : &arg0->positionX, n, (short *)&r);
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
    if (arg0->lookAngleY - dy < -0x2000) {
        arg0->lookAngleY += 0x4000;
    }
    if (arg0->lookAngleY - dy > 0x2000) {
        arg0->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->lookAngleX = dx;
        arg0->lookAngleY = dy;
        arg0->lookAngleZ = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->lookAngleX, dx) >> 2) + 2;
        sy = (ADIFF(arg0->lookAngleY, dy) >> 2) + 2;
        sz = (ADIFF(arg0->lookAngleZ, dz) >> 2) + 2;
        if (arg0->lookAngleX < dx) {
            arg0->lookAngleX += sx;
        }
        if (dx < arg0->lookAngleX) {
            arg0->lookAngleX -= sx;
        }
        if (arg0->lookAngleY < dy) {
            arg0->lookAngleY += sy;
        }
        if (dy < arg0->lookAngleY) {
            arg0->lookAngleY -= sy;
        }
        if (arg0->lookAngleZ < dz) {
            arg0->lookAngleZ += sz;
        }
        if (dz < arg0->lookAngleZ) {
            arg0->lookAngleZ -= sz;
        }
        if (ADIFF(arg0->lookAngleX, dx) < sx) {
            arg0->lookAngleX = dx;
        }
        if (ADIFF(arg0->lookAngleY, dy) < sy) {
            arg0->lookAngleY = dy;
        }
        if (ADIFF(arg0->lookAngleZ, dz) < sz) {
            arg0->lookAngleZ = dz;
        }
    }
    rot = (SVECTOR *)&arg0->lookAngleX;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
}

void updateCameraBoomAndRotation(StageCamera *arg0)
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
        n = arg0->cameraTargetSlot;
    } else {
        n = -1;
    }
    getCameraTargetAngles((arg0->flagsAndSlot & 0x100) ? (s32 *)arg0->sourcePose : &arg0->positionX, n, (short *)&r);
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
    if (arg0->lookAngleY - dy < -0x2000) {
        arg0->lookAngleY += 0x4000;
    }
    if (arg0->lookAngleY - dy > 0x2000) {
        arg0->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->lookAngleX = dx;
        arg0->lookAngleY = dy;
        arg0->lookAngleZ = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->lookAngleX, dx) + 2) >> 2;
        sy = (ADIFF(arg0->lookAngleY, dy) + 2) >> 2;
        sz = (ADIFF(arg0->lookAngleZ, dz) + 2) >> 2;
        if (arg0->lookAngleX < dx) {
            arg0->lookAngleX += sx;
        }
        if (dx < arg0->lookAngleX) {
            arg0->lookAngleX -= sx;
        }
        if (arg0->lookAngleY < dy) {
            arg0->lookAngleY += sy;
        }
        if (dy < arg0->lookAngleY) {
            arg0->lookAngleY -= sy;
        }
        if (arg0->lookAngleZ < dz) {
            arg0->lookAngleZ += sz;
        }
        if (dz < arg0->lookAngleZ) {
            arg0->lookAngleZ -= sz;
        }
        if (ADIFF(arg0->lookAngleX, dx) < sx) {
            arg0->lookAngleX = dx;
        }
        if (ADIFF(arg0->lookAngleY, dy) < sy) {
            arg0->lookAngleY = dy;
        }
        if (ADIFF(arg0->lookAngleZ, dz) < sz) {
            arg0->lookAngleZ = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->lookAngleX;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&arg0->boomX);
    gte_rtv0();
    gte_stlvnl(&out);
    arg0->positionOffsetX = out.vx << 6;
    arg0->positionOffsetY = out.vy << 6;
    arg0->positionOffsetZ = out.vz << 6;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
}

void updateTargetTrackingCamera(StageCamera *arg0, s32 arg1)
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

    getCameraTargetAngles((arg0->flagsAndSlot & 0x100) ? (s32 *)arg0->sourcePose : &arg0->positionX, arg1, (short *)&r);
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
    if (arg0->lookAngleY - dy < -0x2000) {
        arg0->lookAngleY += 0x4000;
    }
    if (arg0->lookAngleY - dy > 0x2000) {
        arg0->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->lookAngleX = dx;
        arg0->lookAngleY = dy;
        arg0->lookAngleZ = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->lookAngleX, dx) + 2) >> 2;
        sy = (ADIFF(arg0->lookAngleY, dy) + 2) >> 2;
        sz = (ADIFF(arg0->lookAngleZ, dz) + 2) >> 2;
        if (arg0->lookAngleX < dx) {
            arg0->lookAngleX += sx;
        }
        if (dx < arg0->lookAngleX) {
            arg0->lookAngleX -= sx;
        }
        if (arg0->lookAngleY < dy) {
            arg0->lookAngleY += sy;
        }
        if (dy < arg0->lookAngleY) {
            arg0->lookAngleY -= sy;
        }
        if (arg0->lookAngleZ < dz) {
            arg0->lookAngleZ += sz;
        }
        if (dz < arg0->lookAngleZ) {
            arg0->lookAngleZ -= sz;
        }
        if (ADIFF(arg0->lookAngleX, dx) < sx) {
            arg0->lookAngleX = dx;
        }
        if (ADIFF(arg0->lookAngleY, dy) < sy) {
            arg0->lookAngleY = dy;
        }
        if (ADIFF(arg0->lookAngleZ, dz) < sz) {
            arg0->lookAngleZ = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->lookAngleX;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&arg0->boomX);
    gte_rtv0();
    gte_stlvnl(&out);
    arg0->positionOffsetX = out.vx << 6;
    arg0->positionOffsetY = out.vy << 6;
    arg0->positionOffsetZ = out.vz << 6;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
}

void applyCameraInput(StageCamera *arg0)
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
    if (arg0->lookAngleY - dy < -0x2000) {
        arg0->lookAngleY += 0x4000;
    }
    if (arg0->lookAngleY - dy > 0x2000) {
        arg0->lookAngleY -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->lookAngleX = dx;
        arg0->lookAngleY = dy;
        arg0->lookAngleZ = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->lookAngleX, dx) + 2) >> 2;
        sy = (ADIFF(arg0->lookAngleY, dy) + 2) >> 2;
        sz = (ADIFF(arg0->lookAngleZ, dz) + 2) >> 2;
        if (arg0->lookAngleX < dx) {
            arg0->lookAngleX += sx;
        }
        if (dx < arg0->lookAngleX) {
            arg0->lookAngleX -= sx;
        }
        if (arg0->lookAngleY < dy) {
            arg0->lookAngleY += sy;
        }
        if (dy < arg0->lookAngleY) {
            arg0->lookAngleY -= sy;
        }
        if (arg0->lookAngleZ < dz) {
            arg0->lookAngleZ += sz;
        }
        if (dz < arg0->lookAngleZ) {
            arg0->lookAngleZ -= sz;
        }
        if (ADIFF(arg0->lookAngleX, dx) < sx) {
            arg0->lookAngleX = dx;
        }
        if (ADIFF(arg0->lookAngleY, dy) < sy) {
            arg0->lookAngleY = dy;
        }
        if (ADIFF(arg0->lookAngleZ, dz) < sz) {
            arg0->lookAngleZ = dz;
        }
    }
    composeOrientationDelta((SVECTOR *)&arg0->angleX, (SVECTOR *)&arg0->lookAngleX, (SVECTOR *)&arg0->angleX);
}

void updateOscillatingCameraBoom(StageCamera *arg0)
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
    arg0->lookAngleZ = 0;
    x = ((u16 *)angleSinTable)[x & 0xFC0];
    dy = 0x1000 - ((s16)x >> 2);
    dx = -dy;
    dy *= 2;
    arg0->lookAngleX = dx;
    arg0->lookAngleY = dy;
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->lookAngleX;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    sx = arg0->boomX;
    sy = arg0->boomY;
    sz = arg0->boomZ;
    v.vx = sx;
    v.vy = sy;
    v.vz = sz;
    gte_SetRotMatrix(pm1);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    arg0->positionOffsetX = out.vx << 6;
    arg0->positionOffsetY = out.vy << 6;
    arg0->positionOffsetZ = out.vz << 6;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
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

void setCameraMode(StageCamera *arg0, s32 arg1, SceneObject *arg2)
{
    s32 sel = -1;
    s32 idx = -1;

    requestCameraDeltaReset(arg0);
    if (arg1 & 0x401) {
        sel = arg2->flags & 0x3F;
    }
    if (arg1 & 0xDFF) {
        arg0->flagsAndSlot &= ~0x3F;
        arg0->flagsAndSlot |= (arg2->flags & 0x3F) | 0x100;
        arg0->sourceObjectSlot = arg2->flags & 0x3F;
        arg0->sourcePose = &arg2->position;
        arg0->positionOffsetX = 0;
        arg0->positionOffsetY = 0;
        arg0->positionOffsetZ = 0;
        arg0->angleOffsetX = 0;
        arg0->angleOffsetY = 0;
        arg0->angleOffsetZ = 0;
        idx = arg2->flags & 0x3F;
        arg0->sourceObjectSlot = idx;
        arg0->hiddenObjectSlot = sel;
    } else {
        arg0->hiddenObjectSlot = idx;
        arg0->flagsAndSlot &= ~0x100;
    }
    arg0->mode = arg1;
    arg0->modeFrame = 0;
    arg0->replayPhase = 0;
    arg0->orbitAngleX = 0;
    arg0->orbitAngleY = 0;
    arg0->orbitAngleZ = 0;
    arg0->fDC = 0;
    arg0->fE0 = 0;
    arg0->orbitDistance = 0;
}

void setPlayerCameraMode(int arg0)
{
    StageCamera *temp;
    int flag;

    temp = stageScene->activeCamera;
    flag = temp->mode;
    if (!(flag & 0x800)) {
        int mode = 1;
        if (arg0)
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

void setCrashCameraPreset(s32 arg0)
{
    CameraModeTable local = cameraPresetModes;

    setCameraMode(stageScene->activeCamera, local.modes[arg0], *sceneObjectSlots);
    setStageHudVisible(0);
}

void setSiteDecelerationCamera(s32 arg0)
{
    s32 n;
    s32 a;

    if (arg0 != 0) {
        n = 0x100;
        a = 0;
    } else {
        n = 0x80;
        a = 1;
    }
    setStageHudVisible(a);
    setCameraMode(stageScene->activeCamera, n, *sceneObjectSlots);
}

void setInitialFlightCamera(s32 arg0)
{
    s32 arg1;

    arg0 &= 0x6300;
    if (arg0 != 0) {
        arg1 = 0x400;
    } else {
        if (gameDisplayState->playerCameraChoice != 0) {
            arg1 = 2;
        } else {
            arg1 = 1;
        }
    }

    setCameraMode(stageScene->activeCamera, arg1, sceneObjectSlots[0]);
    setStageHudVisible(1);
}

void setReplayCameraMode(void) {
    setCameraMode(stageScene->activeCamera, 0x200, *sceneObjectSlots);
    setStageHudVisible(0);
}
