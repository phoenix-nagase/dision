#ifndef ACE3_AXES_H
#define ACE3_AXES_H

#include "structs.h"

#define AXIS_ABS(v) ((v) >= 0 ? (v) : -(v))

static inline void smooth_axes(AxisState *p, AxisFilter *f, s32 x, s32 y, s32 z, s32 throttle)
{
    s32 stepX, stepY, stepZ, brake;

    stepZ = (AXIS_ABS(f->z - z) >> 2) + 2;
    stepX = (AXIS_ABS(f->x - x) >> 2) + 2;
    stepY = (AXIS_ABS(f->y - y) >> 2) + 2;
    if (f->z > z)
        f->z -= stepZ;
    if (f->z < z)
        f->z += stepZ;
    if (f->x > x)
        f->x -= stepX;
    if (f->x < x)
        f->x += stepX;
    if (f->y > y)
        f->y -= stepY;
    if (f->y < y)
        f->y += stepY;
    if (AXIS_ABS(f->z - z) < stepZ)
        f->z = z;
    if (AXIS_ABS(f->x - x) < stepX)
        f->x = x;
    if (AXIS_ABS(f->y - y) < stepY)
        f->y = y;

    brake = 0;
    if (throttle < -0x800)
        brake = -(throttle + 0x800) << 1;
    if (f->brake < brake)
        f->brake += 0x80;
    if (f->brake > brake)
        f->brake -= 0x80;
    f->throttle = (p->throttle + 0x1000) >> 1;
}

static inline void clamp_axes(AxisState *p, s32 maxX, s32 maxY, s32 maxZ)
{
    if (p->x < -maxX)
        p->x = -maxX;
    if (p->x > maxX)
        p->x = maxX;
    if (p->y < -maxY)
        p->y = -maxY;
    if (p->y > maxY)
        p->y = maxY;
    if (p->z < -maxZ)
        p->z = -maxZ;
    if (p->z > maxZ)
        p->z = maxZ;
    if (p->throttle < -0x1000)
        p->throttle = -0x1000;
    if (p->throttle > 0x1000)
        p->throttle = 0x1000;
}

#endif /* ACE3_AXES_H */
