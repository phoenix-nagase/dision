#include "ace3/sound_stream.h"

void buildYxzRotationQ12(SVECTOR *angles, MATRIX *matrix)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)angles->vx;
    z = (u16)angles->vz;
    y = (u16)angles->vy;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    matrix->m[0][2] = m02 >> 16;
    gte_gpf0_b();
    m10 >>= 16;
    m11 >>= 16;
    matrix->m[1][0] = m10;
    matrix->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    matrix->m[2][2] = m22 >> 16;
    gte_gpf0_b();
    q = cycz >> 14;
    matrix->m[1][2] = -sx >> 2;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    matrix->m[0][1] = (u - cysz) >> 16;
    gte_gpf0_b();
    matrix->m[2][0] = (v - sycz) >> 16;
    matrix->m[2][1] = (sysz + w) >> 16;
    gte_mfc2_n(k, 25);
    matrix->m[0][0] = (cycz + k) >> 16;
}

void buildTransposedYxzRotationQ12(SVECTOR *angles, MATRIX *matrix)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)angles->vx;
    z = (u16)angles->vz;
    y = (u16)angles->vy;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    matrix->m[2][0] = m02 >> 16;
    gte_gpf0_b();
    m10 >>= 16;
    m11 >>= 16;
    matrix->m[0][1] = m10;
    matrix->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    matrix->m[2][2] = m22 >> 16;
    gte_gpf0_b();
    q = cycz >> 14;
    matrix->m[2][1] = -sx >> 2;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    matrix->m[1][0] = (u - cysz) >> 16;
    gte_gpf0_b();
    matrix->m[0][2] = (v - sycz) >> 16;
    matrix->m[1][2] = (sysz + w) >> 16;
    gte_mfc2_n(k, 25);
    matrix->m[0][0] = (cycz + k) >> 16;
}

void buildYxzRotationQ14(SVECTOR *angles, MATRIX *matrix)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)angles->vx;
    z = (u16)angles->vz;
    y = (u16)angles->vy;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    matrix->m[0][2] = m02 >> 14;
    gte_gpf0_b();
    m10 >>= 14;
    m11 >>= 14;
    matrix->m[1][0] = m10;
    matrix->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    matrix->m[2][2] = m22 >> 14;
    gte_gpf0_b();
    q = cycz >> 14;
    matrix->m[1][2] = -sx;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    matrix->m[0][1] = (u - cysz) >> 14;
    gte_gpf0_b();
    matrix->m[2][0] = (v - sycz) >> 14;
    matrix->m[2][1] = (sysz + w) >> 14;
    gte_mfc2_n(k, 25);
    matrix->m[0][0] = (cycz + k) >> 14;
}

void buildZxyRotationQ14(SVECTOR *angles, MATRIX *matrix)
{
    int x;
    int y;
    int z;
    int cx;
    int cy;
    int sy;
    int sz;
    int sx;
    int cz;
    int cxsz;
    int cxsy;
    int cxcy;
    int czcx;
    int czcy;
    int czsy;
    int szcy;
    int szsy;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)angles->vx;
    y = (u16)angles->vy;
    z = (u16)angles->vz;
    cx = angleSinTable[(x & 0x3FFF) + 0x1000];
    cy = angleSinTable[(y & 0x3FFF) + 0x1000];
    sy = angleSinTable[y & 0x3FFF];
    sz = angleSinTable[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(sy, 10);
    gte_mtc2(cy, 11);
    sx = angleSinTable[x & 0x3FFF];
    gte_gpf0_b();
    cz = angleSinTable[(z & 0x3FFF) + 0x1000];
    gte_mfc2(cxsz, 25);
    gte_mfc2(cxsy, 26);
    gte_mfc2(cxcy, 27);
    gte_mtc2(cz, 8);
    gte_mtc2(cx, 9);
    gte_mtc2(cy, 10);
    gte_mtc2(sy, 11);
    matrix->m[0][1] = -cxsz >> 14;
    gte_gpf0_b();
    matrix->m[2][0] = -cxsy >> 14;
    matrix->m[2][1] = sx;
    gte_mfc2(czcx, 25);
    gte_mfc2(czcy, 26);
    gte_mfc2(czsy, 27);
    gte_mtc2(sz, 8);
    gte_mtc2(cy, 9);
    gte_mtc2(sy, 10);
    matrix->m[2][2] = cxcy >> 14;
    gte_gpf0_b();
    r = czsy >> 14;
    czcx >>= 14;
    p = czcy >> 14;
    matrix->m[1][1] = czcx;
    gte_mfc2(szsy, 26);
    gte_mfc2(szcy, 25);
    q = szsy >> 14;
    gte_mtc2(sx, 8);
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    r = szcy >> 14;
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    gte_mtc2(r, 9);
    matrix->m[0][0] = (czcy - w) >> 14;
    gte_gpf0_b();
    matrix->m[1][0] = (szcy + u) >> 14;
    matrix->m[1][2] = (szsy - v) >> 14;
    gte_mfc2_n(k, 25);
    matrix->m[0][2] = (czsy + k) >> 14;
}

int angleAtan2(int a0, int a1)
{
    int i = 0;
    int oct = 0;
    int flip = 0;
    int tbl[8] = { 0, 0x1000, 0x2000, 0x1000, 0x4000, 0x3000, 0x2000, 0x3000 };
    int v;

    if (a1 == 0 && a0 == 0) {
        return 0;
    }
    if (a0 < 0) {
        oct += 4;
        a0 = -a0;
        flip ^= 1;
    }
    if (a1 < 0) {
        oct += 2;
        a1 = -a1;
        flip ^= 1;
    }
    if (a0 < a1) {
        if (a1 != 0) {
            i = (a0 << 11) / a1;
        }
    } else {
        if (a1 != a0) {
            oct += 1;
            flip ^= 1;
        }
        if (a0 != 0) {
            i = (a1 << 11) / a0;
        }
    }
    v = angleAtanTable[i];
    if (flip) {
        v = -v;
    }
    v += tbl[oct];
    if (v >= 0x2000) {
        v -= 0x4000;
    }
    return v;
}

int angleAsin(int a0)
{
    int a1;
    int t;

    a1 = a0;
    t = a0;
    if (t < 0)
        t = -t;
    if (t >= 0x4001)
        t = 0x4000;
    t = angleAsinTable[t];
    if (a1 < 0)
        t = -t;
    return t;
}

void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v)
{
    MATRIX buf;

    buildYxzRotationQ14(r, &buf);
    ApplyMatrixLV(&buf, m, v);
    v->vx = v->vx >> 2;
    v->vy = v->vy >> 2;
    v->vz = v->vz >> 2;
}

static const VECTOR orientationForward = {0, 0, 0x4000, 0};
static const VECTOR orientationUp = {0, -0x4000, 0, 0};

#define ABS(v) ((v) >= 0 ? (v) : -(v))

/* Turns the orientation rot by the small rotation delta and writes the
   resulting angles back. Two reference vectors go through delta's matrix and
   then rot's; the new pitch and yaw come from the first, the roll from the
   second after undoing pitch and yaw, and all three are folded back into
   range. Near the poles (|pitch| close to 0x1000) small pitch and yaw steps
   are doubled, up to three times. */
void applyOrientationDelta(SVECTOR *rot, SVECTOR *delta)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR forward = orientationForward;
    VECTOR up = orientationUp;
    VECTOR turnedForward;
    VECTOR turnedUp;
    s32 x;
    s32 y;
    s32 z;
    s32 r;

    sv.vx = delta->vx;
    sv.vy = delta->vy;
    sv.vz = delta->vz;
    if (ABS(rot->vx) > 0xF90 && ABS(sv.vx) < 8) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xF88 && ABS(sv.vy) < 8) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFC8 && ABS(sv.vx) < 12) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFC0 && ABS(sv.vy) < 12) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFE0 && ABS(sv.vx) < 16) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFDA && ABS(sv.vy) < 16) {
        sv.vy <<= 1;
    }
    buildYxzRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&forward, &turnedForward);
    ApplyRotMatrixLV(&up, &turnedUp);
    buildYxzRotationQ14(rot, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedForward, &turnedForward);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 4;
    turnedUp.vy >>= 4;
    turnedUp.vz >>= 4;
    x = angleAsin(-turnedForward.vy >> 4);
    r = angleAtan2(-turnedForward.vx, turnedForward.vz);
    y = -r;
    sv.vx = -x;
    sv.vy = r;
    sv.vz = 0;
    buildZxyRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 2;
    turnedUp.vy >>= 2;
    turnedUp.vz >>= 2;
    z = angleAtan2(turnedUp.vx, -turnedUp.vy);
    if (x > 0x1000) {
        x = 0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (x < -0x1000) {
        x = -0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (y >= 0x2000) {
        y -= 0x4000;
    }
    if (y < -0x2000) {
        y += 0x4000;
    }
    if (z >= 0x2000) {
        z -= 0x4000;
    }
    if (z < -0x2000) {
        z += 0x4000;
    }
    rot->vx = x;
    rot->vy = y;
    rot->vz = z;
}

/* applyOrientationDelta with the result written to out instead of back to rot. */
void composeOrientationDelta(SVECTOR *rot, SVECTOR *delta, SVECTOR *out)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR forward = orientationForward;
    VECTOR up = orientationUp;
    VECTOR turnedForward;
    VECTOR turnedUp;
    s32 x;
    s32 y;
    s32 z;
    s32 r;

    sv.vx = delta->vx;
    sv.vy = delta->vy;
    sv.vz = delta->vz;
    if (ABS(rot->vx) > 0xF90 && ABS(sv.vx) < 8) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xF88 && ABS(sv.vy) < 8) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFC8 && ABS(sv.vx) < 12) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFC0 && ABS(sv.vy) < 12) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFE0 && ABS(sv.vx) < 16) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFDA && ABS(sv.vy) < 16) {
        sv.vy <<= 1;
    }
    buildYxzRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&forward, &turnedForward);
    ApplyRotMatrixLV(&up, &turnedUp);
    buildYxzRotationQ14(rot, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedForward, &turnedForward);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 4;
    turnedUp.vy >>= 4;
    turnedUp.vz >>= 4;
    x = angleAsin(-turnedForward.vy >> 4);
    r = angleAtan2(-turnedForward.vx, turnedForward.vz);
    y = -r;
    sv.vx = -x;
    sv.vy = r;
    sv.vz = 0;
    buildZxyRotationQ14(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&turnedUp, &turnedUp);
    turnedUp.vx >>= 2;
    turnedUp.vy >>= 2;
    turnedUp.vz >>= 2;
    z = angleAtan2(turnedUp.vx, -turnedUp.vy);
    if (x > 0x1000) {
        x = 0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (x < -0x1000) {
        x = -0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (y >= 0x2000) {
        y -= 0x4000;
    }
    if (y < -0x2000) {
        y += 0x4000;
    }
    if (z >= 0x2000) {
        z -= 0x4000;
    }
    if (z < -0x2000) {
        z += 0x4000;
    }
    out->vx = x;
    out->vy = y;
    out->vz = z;
}

s32 getTargetAnglesWithRoll(s32 *a0, VECTOR *a1, s16 *out)
{
    MATRIX m;
    VECTOR v;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 a;
    s32 b;
    s32 sh;

    buildTransposedYxzRotationQ12((SVECTOR *)(a0 + 4), &m);
    gte_SetRotMatrix(&m);
    x = (a0[0] - a1->vx) >> 12;
    y = (a0[1] - a1->vy) >> 12;
    z = (a0[2] - a1->vz) >> 12;
    a = x >= 0 ? x : -x;
    a += y >= 0 ? y : -y;
    a += z >= 0 ? z : -z;
    if (a > 0xAFFF) {
        len = 0x100000;
    } else {
        len = gteVectorLength(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    a = (x >= 0 ? x : -x) + (z >= 0 ? z : -z);
    if (a > 0x57FFF) {
        b = 0x100000;
    } else {
        sh = 3;
        if (a <= 0xAFFF) {
            sh = 0;
        }
        b = gteVectorLength(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = angleAtan2(y, b);
    out[1] = -angleAtan2(x, -z);
    out[2] = -angleAtan2(x, y);
    if ((out[1] >= 0 ? out[1] : -out[1]) > 0x1000) {
        len = -len;
    }
    return len;
}

/* The angles from a0 (a position, then a rotation at +0x10) toward the point
   a1, taking only the first two of a0's own angles: the offset in 1/4096
   units goes through the inverse rotation, and pitch, yaw and a third angle
   come from angleAtan2. Returns the distance (0x100000 when out of range
   for the square root), negated when the yaw is past a quarter turn.
   getTargetAnglesWithRoll is the same with all three of a0's angles. */
s32 getTargetAnglesIgnoringRoll(s32 *a0, s32 *a1, s16 *out)
{
    MATRIX m;
    VECTOR v;
    SVECTOR sv;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 a;
    s32 b;
    s32 sh;

    sv.vx = ((SVECTOR *)(a0 + 4))->vx;
    sv.vy = ((SVECTOR *)(a0 + 4))->vy;
    sv.vz = 0;
    buildTransposedYxzRotationQ12(&sv, &m);
    gte_SetRotMatrix(&m);
    x = (a0[0] - a1[0]) >> 12;
    y = (a0[1] - a1[1]) >> 12;
    z = (a0[2] - a1[2]) >> 12;
    a = x >= 0 ? x : -x;
    a += y >= 0 ? y : -y;
    a += z >= 0 ? z : -z;
    if (a > 0xAFFF) {
        len = 0x100000;
    } else {
        len = gteVectorLength(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    a = (x >= 0 ? x : -x) + (z >= 0 ? z : -z);
    if (a > 0x57FFF) {
        b = 0x100000;
    } else {
        sh = 3;
        if (a <= 0xAFFF) {
            sh = 0;
        }
        b = gteVectorLength(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = angleAtan2(y, b);
    out[1] = -angleAtan2(x, -z);
    out[2] = -angleAtan2(x, y);
    if ((out[1] >= 0 ? out[1] : -out[1]) > 0x1000) {
        len = -len;
    }
    return len;
}

void vectorToPitchYaw(VECTOR *v, SVECTOR *out)
{
    int x, y, z;
    int s, horizontal, shift, pitch, yaw;
    int lim;

    lim = 0xAFFFF;
    x = v->vx;
    z = v->vz;
    y = v->vy;

    s = abs(x) + abs(z);
    if (s <= lim) {
        int px = x;
        int pz = z;
        shift = 0;
        if (s > 0xB000) {
            px = x >> 4;
            pz = z >> 4;
            shift = 4;
        }
        horizontal = gteVectorLength(px, 0, pz) << shift;
    } else {
        horizontal = 0x100000;
    }
    pitch = angleAtan2(-y, horizontal);
    yaw = angleAtan2(x, z);
    if (pitch > 0x1000) {
        pitch = 0x2000 - pitch;
        yaw += 0x2000;
    }
    if (pitch < -0x1000) {
        pitch = -0x2000 - pitch;
        yaw += 0x2000;
    }
    if (yaw >= 0x2000)
        yaw -= 0x4000;
    if (yaw < -0x2000)
        yaw += 0x4000;
    out->vx = pitch;
    out->vy = yaw;
    out->vz = 0;
}

void q12VectorToPitchYaw(int *v, short *out)
{
    int a, b, c, x, y, z, s, shift, d, pitch, yaw, ax, az;

    a = v[0];
    b = v[1];
    c = v[2];
    x = a >> 12;
    y = b >> 12;
    z = c >> 12;
    s = abs(x) + abs(z);
    if (s <= 0xAFFFF) {
        ax = x;
        az = z;
        shift = 0;
        if (s > 0xB000) {
            ax = a >> 16;
            az = c >> 16;
            shift = 4;
        }
        d = gteVectorLength(ax, 0, az) << shift;
    } else {
        d = 0x100000;
    }
    pitch = angleAtan2(-y, d);
    yaw = angleAtan2(x, z);
    if (pitch > 0x1000) {
        pitch = 0x2000 - pitch;
        yaw += 0x2000;
    }
    if (pitch < -0x1000) {
        pitch = -0x2000 - pitch;
        yaw += 0x2000;
    }
    if (yaw >= 0x2000) {
        yaw -= 0x4000;
    }
    if (yaw < -0x2000) {
        yaw += 0x4000;
    }
    out[0] = pitch;
    out[1] = yaw;
    out[2] = 0;
}

int evaluateNegatedQ12Ramp(int value)
{
    int delta;

    value = (s32)(0u - (u32)value) >> 12;
    if (value < 0)
        value = 0;
    if (value > 55000)
        value = 55000;
    delta = 30873;
    delta = value * delta / 55000;
    return 232307 - delta;
}
