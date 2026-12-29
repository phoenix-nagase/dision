#include "ace3/flight_replay.h"

void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v);

void moveFreeCameraFromPad(Unk800B3B94 *cam, Unk800B3B94 *step, VECTOR *move, s32 buttons)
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
    queueHex(x, 0xB4, ((Unk800BCE54_28 *)arg)->flagsAndSlot, 8);
    queueHex(x, 0xBA, ((Unk800BCE54_28 *)arg)->mode, 8);
    queueDecimal(x, 0xC0, ((Unk800BCE54_28 *)arg)->positionX >> 12, 0x207);
    queueDecimal(x, 0xC6, ((Unk800BCE54_28 *)arg)->positionY >> 12, 0x207);
    queueDecimal(x, 0xCC, ((Unk800BCE54_28 *)arg)->positionZ >> 12, 0x207);
    queueDecimal(x, 0xD2, ((Unk800BCE54_28 *)arg)->angleX, 0x207);
    queueDecimal(x, 0xD8, ((Unk800BCE54_28 *)arg)->angleY, 0x207);
    queueDecimal(x, 0xDE, ((Unk800BCE54_28 *)arg)->angleZ, 0x207);
}

void adjustCameraOrbitFromPad(Unk800BCE54_28 *p, int flags)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and the speed term share one variable; a pointer local set once is loaded after the angles, and apart the subtractions move ahead of the fE4 load */
    s32 tx, ty, tz;
    u16 t;
    s32 dx, dy, dz;

    if (flags & 0x40) {
        if (p->fD4 < 0x1000) {
            p->fD4 += 0x80;
        }
    }
    if (flags & 0x10) {
        if (p->fD4 >= -0xFFF) {
            p->fD4 -= 0x80;
        }
    }
    if (flags & 0x80) {
        t = p->fD6;
        p->fD6 = t - 0x80;
        if (p->fD6 < -0x2000) {
            p->fD6 = t + 0x3F80;
        }
    }
    if (flags & 0x20) {
        t = p->fD6;
        p->fD6 = t + 0x80;
        if (p->fD6 > 0x2000) {
            p->fD6 = t - 0x3F80;
        }
    }
    if (flags & 0x400) {
        if (p->fE4 <= 0x31FFFF) {
            p->fE4 += 0xA000;
        }
    }
    if (flags & 0x800) {
        if (p->fE4 > 0) {
            p->fE4 -= 0xA000;
        }
    }
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    tz = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    q = -p->fE4 >> 7;
    dx -= tx;
    dy -= ty;
    dz -= tz;
    in.vz = q;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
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

void setCameraScale(Unk800BCE54_28 *view, int scale)
{
    view->projectionScale = (short)scale;
    func_800A7138(scale);
    setDepthCueRange(view->depthCueNear, view->depthCueFar, scale);
}

int setCameraRange(Unk800BCE54_28 *view, int lower, int upper, int scale, s16 *thresholds)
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

void requestCameraDeltaReset(Unk800BCE54_28 *arg0)
{
    arg0->flagsAndSlot |= 0x400;
}

void initCamera(Unk800BCE54_28 *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4)
{
    arg0->flagsAndSlot = 0;
    arg0->projectionScale = arg1;
    arg0->fC4 = 0;
    arg0->fC8 = 0;
    arg0->f1C = -0xA0;
    arg0->f1E = -RENDER_CENTER_Y;
    arg0->screenWidth = 0x140;
    arg0->screenHeight = RENDER_HEIGHT;
    arg0->depthCueNear = arg2;
    arg0->depthCueFar = arg3;
    arg0->f2C = arg4->vx << 6;
    arg0->f2E = arg4->vy << 6;
    arg0->f30 = arg4->vz << 6;
    arg0->positionX = 0;
    arg0->positionY = 0xFFB50000;
    arg0->positionZ = 0;
    arg0->angleX = 0;
    arg0->angleY = 0;
    arg0->angleZ = 0;
    arg0->fB4 = 0;
    arg0->fB6 = 0;
    arg0->fB8 = 0;
    arg0->fBC = -1;
    arg0->fC0 = -1;
    arg0->fEC = 0;
    arg0->fF0 = 0;
    arg0->f11C = 0;
    arg0->f11E = 0;
    arg0->f120 = 0;
    arg0->f10C = 0;
    arg0->f110 = 0;
    arg0->f114 = 0;
    arg0->f144 = 0;
    arg0->f146 = 0;
    arg0->f148 = 0;
    arg0->f134 = 0;
    arg0->f138 = 0;
    arg0->f13C = 0;
    arg0->f124 = 0;
    arg0->f128 = 0;
    arg0->f12C = 0;
    arg0->f14C = 0;
    arg0->f150 = 0;
    arg0->f154 = 0;
    arg0->f15C = 0;
    arg0->f15E = 0;
    if (gameDisplayState->playerCameraChoice != 0) {
        arg0->mode = 2;
    } else {
        arg0->mode = 1;
    }
    setCameraMode(arg0, arg0->mode, sceneObjectSlots[arg0->fC8]);
}

void getCameraTargetAngles(s32 *a0, s32 n, short *out)
{
    Unk800BCE4C *p;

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

void updateCameraLookRotation(Unk800BCE54_28 *arg0)
{
    SVECTOR r;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;
    s32 n;

    if (gameDisplayState->input.held & 0x2000) {
        n = arg0->fBC;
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
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) >> 2) + 2;
        sy = (ADIFF(arg0->fB6, dy) >> 2) + 2;
        sz = (ADIFF(arg0->fB8, dz) >> 2) + 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    rot = (SVECTOR *)&arg0->fB4;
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

void updateCameraBoomAndRotation(Unk800BCE54_28 *arg0)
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
        n = arg0->fBC;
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
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) + 2) >> 2;
        sy = (ADIFF(arg0->fB6, dy) + 2) >> 2;
        sz = (ADIFF(arg0->fB8, dz) + 2) >> 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->fB4;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&arg0->f2C);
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

void updateTargetTrackingCamera(Unk800BCE54_28 *arg0, s32 arg1)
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
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) + 2) >> 2;
        sy = (ADIFF(arg0->fB6, dy) + 2) >> 2;
        sz = (ADIFF(arg0->fB8, dz) + 2) >> 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->fB4;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&arg0->f2C);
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

void applyCameraInput(Unk800BCE54_28 *arg0)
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
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) + 2) >> 2;
        sy = (ADIFF(arg0->fB6, dy) + 2) >> 2;
        sz = (ADIFF(arg0->fB8, dz) + 2) >> 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    composeOrientationDelta((SVECTOR *)&arg0->angleX, (SVECTOR *)&arg0->fB4, (SVECTOR *)&arg0->angleX);
}

void updateOscillatingCameraBoom(Unk800BCE54_28 *arg0)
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
    arg0->fB8 = 0;
    x = ((u16 *)angleSinTable)[x & 0xFC0];
    dy = 0x1000 - ((s16)x >> 2);
    dx = -dy;
    dy *= 2;
    arg0->fB4 = dx;
    arg0->fB6 = dy;
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->fB4;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    sx = arg0->f2C;
    sy = arg0->f2E;
    sz = arg0->f30;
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

void stepReverseYawCrashOrbit(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    u16 t;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->fD0 == 0) {
        p->fE4 = -p->f30 << 6;
        t = p->angleY;
        p->fD6 = t + 0x2000;
        if (p->fD6 < -0x2000) {
            p->fD6 = t + 0x6000;
        }
        if (p->fD6 > 0x2000) {
            p->fD6 -= 0x4000;
        }
    }
    if (p->fE4 <= 0xAEFFFF) {
        p->fE4 += a * 10 / 4096 * 4096;
    }
    if (p->fD4 >= -0x7FF) {
        p->fD4 -= a / 128;
    }
    p->fD6 += a / 128;
    if (p->fD6 > 0x2000) {
        p->fD6 -= 0x4000;
    }
    n = p->fD0;
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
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

void stepRollDampedCrashOrbit(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->fD0 == 0) {
        p->fE4 = 0x190000 - (p->f30 << 6);
        p->fD6 = p->angleY;
        p->fD8 = p->angleZ;
    }
    if (p->fE4 <= 0xAEFFFF) {
        p->fE4 += a * 20 / 4096 * 4096;
    }
    if (p->fD4 >= -0x7FF) {
        p->fD4 -= a / 128;
    }
    if (p->fD8 > 0x10) {
        p->fD8 -= 0x10;
    }
    if (p->fD8 < -0x10) {
        p->fD8 += 0x10;
    }
    if (abs(p->fD8) < 0x10) {
        p->fD8 = 0;
    }
    p->fD6 += a / 128;
    if (p->fD6 > 0x2000) {
        p->fD6 -= 0x4000;
    }
    n = p->fD0;
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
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

void stepCrashPullback(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->fD0 == 0) {
        p->fE4 = 0x190000 - (p->f30 << 6);
        p->fD6 = p->angleY;
        p->fD8 = p->angleZ;
    }
    if (p->fE4 <= 0x3E7FFF) {
        p->fE4 += a * 10 / 4096 * 4096;
    }
    if (p->fD8 > 0x10) {
        p->fD8 -= 0x10;
    }
    if (p->fD8 < -0x10) {
        p->fD8 += 0x10;
    }
    if (abs(p->fD8) < 0x10) {
        p->fD8 = 0;
    }
    n = p->fD0;
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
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

void stepSiteCameraSweep(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    s32 b;
    s32 v;
    s16 h;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 5;
    if (a > 0x1000) {
        a = 0x1000;
    }
    v = -(rsin(a >> 1) << 9);
    b = a >> 2;
    a = v / 4096;
    a -= 0xE00;
    b = 0x2000 - (rsin(b) << 1);
    p->fD4 = a;
    h = ((Unk800B3B94 *)p->sourcePose)->rotation.vy + b;
    p->fD6 = h;
    if (h < -0x2000) {
        p->fD6 = h + 0x4000;
    }
    if (p->fD6 > 0x2000) {
        p->fD6 -= 0x4000;
    }
    n = p->f30;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    n = (-n << 10) - (b << 9);
    p->fE4 = n;
    n = p->fD0;
    q = (s32)p->sourcePose;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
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

void setCameraMode(Unk800BCE54_28 *arg0, s32 arg1, Unk800BCE4C *arg2)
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
        arg0->fC8 = arg2->flags & 0x3F;
        arg0->sourcePose = &arg2->position;
        arg0->positionOffsetX = 0;
        arg0->positionOffsetY = 0;
        arg0->positionOffsetZ = 0;
        arg0->angleOffsetX = 0;
        arg0->angleOffsetY = 0;
        arg0->angleOffsetZ = 0;
        idx = arg2->flags & 0x3F;
        arg0->fC8 = idx;
        arg0->fC4 = sel;
    } else {
        arg0->fC4 = idx;
        arg0->flagsAndSlot &= ~0x100;
    }
    arg0->mode = arg1;
    arg0->fD0 = 0;
    arg0->fCC = 0;
    arg0->fD4 = 0;
    arg0->fD6 = 0;
    arg0->fD8 = 0;
    arg0->fDC = 0;
    arg0->fE0 = 0;
    arg0->fE4 = 0;
}

void setPlayerCameraMode(int arg0)
{
    Unk800BCE54_28 *temp;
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
