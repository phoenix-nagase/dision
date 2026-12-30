#include "ace3/model_draw.h"

int findMaxXIndex(VECTOR *points, int count)
{
    int right = 0;
    int i;

    for (i = 1; i < count; i++) {
        if (points[right].vx < points[i].vx)
            right = i;
    }
    return right;
}

int findMinXIndex(VECTOR *points, int count)
{
    int left = 0;
    int i;

    for (i = 1; i < count; i++) {
        if (points[left].vx > points[i].vx)
            left = i;
    }
    return left;
}

s32 testTerrainOriginSides(VECTOR *v, s32 count)
{
    DVECTOR buf[3];
    DVECTOR *xy = buf;
    s32 i, positive;

    positive = 0;
    xy[0].vx = 0;
    xy[0].vy = 0;
    xy[2].vx = v[count - 1].vx >> 1;
    xy[2].vy = v[count - 1].vz >> 1;
    for (i = 0; i < count; i++) {
        xy[1] = xy[2];
        xy[2].vx = v->vx >> 1;
        xy[2].vy = v->vz >> 1;
        if (NormalClip(*(int *)&xy[0], *(int *)&xy[1], *(int *)&xy[2]) > 0)
            positive++;
        v++;
    }
    if (positive == 0 || positive == count)
        i = 1;
    else
        i = 0;
    return i;
}

#define GRID_OUTCODE(p, code, left, top, right, bottom)\
    {                                                 \
        if ((p)->vx < left) (code) |= 1;              \
        else if ((p)->vx > right) (code) |= 2;        \
        if ((p)->vy < top) (code) |= 4;               \
        else if ((p)->vy > bottom) (code) |= 8;       \
    }

s32 clipCenteredScreenSegment(s32 *first, s32 *second, int width, int height)
{
    DVECTOR *a = (DVECTOR *)first;
    DVECTOR *b = (DVECTOR *)second;
    DVECTOR *tmp;
    s32 codeA, codeB, edge, i;
    s32 left = -width, top = -height;

    codeA = codeB = 0;
    GRID_OUTCODE(a, codeA, left, top, width, height);
    GRID_OUTCODE(b, codeB, left, top, width, height);
    for (i = 0; i < 8; i++) {
        if (codeA & codeB)
            return 0;
        if (!(codeA | codeB))
            return 1;
        if (!codeA) {
            tmp = a;
            a = b;
            b = tmp;
            codeB = 0;
        } else if (codeA & 3) {
            edge = codeA & 1 ? left : width;
            a->vy += (b->vy - a->vy) * (edge - a->vx) / (b->vx - a->vx);
            a->vx = edge;
        } else if (codeA & 12) {
            edge = codeA & 4 ? top : height;
            a->vx += (b->vx - a->vx) * (edge - a->vy) / (b->vy - a->vy);
            a->vy = edge;
        }
        codeA = 0;
        GRID_OUTCODE(a, codeA, left, top, width, height);
    }
    return 1;
}

#undef GRID_OUTCODE

s32 intersectTerrainRayWithPlane(VECTOR *origin, VECTOR *ray, s32 planeY, VECTOR *out)
{
    s32 clamp, extent;
    s32 dy = planeY - origin->vy;

    if (ray->vy > 0) {
        if (planeY < origin->vy)
            return 0;
        out->vx = ray->vx * dy / ray->vy;
        out->vz = ray->vz * dy / ray->vy;
        out->vy = dy;
    } else if (ray->vy < 0) {
        if (planeY > origin->vy)
            return 0;
        out->vx = ray->vx * dy / ray->vy;
        out->vz = ray->vz * dy / ray->vy;
        out->vy = dy;
    } else {
        if (planeY != origin->vy)
            return 0;
        out->vx = ray->vx;
        out->vz = ray->vz;
        out->vy = dy;
    }
    extent = ray->vx;
    clamp = extent >= 0 ? out->vx > extent : out->vx < extent;
    if (clamp) {
        out->vx = extent;
        out->vy = ray->vy;
    }
    extent = ray->vz;
    clamp = extent >= 0 ? out->vz > extent : out->vz < extent;
    if (clamp) {
        out->vz = extent;
        out->vy = ray->vy;
    }
    return out->vy != ray->vy;
}

VECTOR *unprojectTerrainEndpoint(SVECTOR *v, VECTOR *out, VECTOR *unused, int d) {
    VECTOR t;
    t.vx = v->vx * v->vz / d;
    t.vy = v->vy * v->vz / d;
    t.vz = v->vz;
    return ApplyRotMatrixLV(&t, out);
}

void projectTerrainPlanePoint(VECTOR *point, DVECTOR *out)
{
    VECTOR v;
    long ofx;
    long ofy;
    s32 h = func_800A70E8();

    ReadGeomOffset(&ofx, &ofy);
    ApplyRotMatrixLV(point, &v);
    if (v.vz == 0) {
        v.vz = 1;
    }
    out->vx = ofx + v.vx * h / v.vz;
    out->vy = ofy + v.vy * h / v.vz;
}

extern s32 terrainFootprintMinX, terrainFootprintMinZ;
extern MATRIX initialProjection;

#define COPY_TERRAIN_XYZ(dst, src) { \
    (dst)->vx = (src).vx; \
    (dst)->vy = (src).vy; \
    (dst)->vz = (src).vz; \
}

#define CLAMP_TERRAIN_AXIS(point, axis) \
    ((point)->axis = (point)->axis < -32768 ? -32768 : (point)->axis > 32767 ? 32767 : (point)->axis)

/* Project the view onto the two horizontal planes and order the footprint
 * vertices. The caller uses the minima to place the grid in world space. */
void projectTerrainFootprint(RECT *view, VECTOR *position, SVECTOR *rotation, TerrainGrid *grid)
{
    struct {
        VECTOR v[24], candidates[4];
        s32 indices[8];
        SVECTOR corners[4], clip[4];
        MATRIX rot, inv, projection;
    } work, *p = &work;
    VECTOR pos;
    DVECTOR screen[8];
    union {
        s32 ids[4];
        VECTOR tmp;
    } scratch;
    s32 order[4], rest[2];
    VECTOR active[3];
    VECTOR points[7];
    VECTOR *origin = &pos;
    long flag, depth;
    s32 distance, x, z, below, mask, selected, i, n, leftIndex;
    s32 left, right, leftCorner, rightCorner, remaining, planes, opposite;
    s32 minX, minZ, diff, available, bit;

    grid->count = 0;
    distance = func_800A70E8();
    x = (view->w >> 1) * 32767 / distance;
    z = (view->h >> 1) * 32767 / distance;
    origin->vx = position->vx >> 12;
    origin->vy = position->vy >> 12;
    origin->vz = position->vz >> 12;
    grid->position.vx = origin->vx;
    grid->position.vy = origin->vy;
    grid->position.vz = origin->vz;
    grid->rotation.vx = rotation->vx;
    grid->rotation.vy = rotation->vy;
    grid->rotation.vz = rotation->vz;

    below = origin->vy < -3000;
    p->corners[0].vx = rotation->vx;
    p->corners[0].vy = 0;
    p->corners[0].vz = rotation->vz;
    RotMatrixYXZ(p->corners, &p->rot);
    TransposeMatrix(&p->rot, &p->inv);
    p->rot.t[0] = p->rot.t[1] = p->rot.t[2] = 0;
    p->inv.t[0] = p->inv.t[1] = p->inv.t[2] = 0;
    p->corners[0].vz = 32767;
    p->corners[0].vx = -x;
    p->corners[0].vy = -z;
    p->corners[1].vz = 32767;
    p->corners[1].vx = x;
    p->corners[1].vy = -z;
    p->corners[2].vz = 32767;
    p->corners[2].vx = x;
    p->corners[2].vy = z;
    p->corners[3].vz = 32767;
    p->corners[3].vx = -x;
    p->corners[3].vy = z;

    /* Bits in mask correspond to v[] indices. The first four are corner
     * rays, 4..7 are clipped endpoints, 8..11 intersect Y=0 and 12..15
     * intersect Y=-3000. The selected mask indexes output slots. */
    mask = 15;
    selected = 0x25;
    SetRotMatrix(&p->rot);
    i = 0;
    SetTransMatrix(&p->rot);
    RotTrans(&p->corners[0], &p->v[0], &flag);
    RotTrans(&p->corners[1], &p->v[1], &flag);
    RotTrans(&p->corners[2], &p->v[2], &flag);
    RotTrans(&p->corners[3], &p->v[3], &flag);
    p->projection = initialProjection;
    p->indices[0] = -1;
    p->indices[2] = findMinXIndex(p->v, 4);
    p->indices[5] = findMaxXIndex(p->v, 4);
    for (; i < 4; i++) {
        if (intersectTerrainRayWithPlane(origin, &p->v[i], 0, &p->v[i + 8]))
            mask |= 0x100 << i;
        if (intersectTerrainRayWithPlane(origin, &p->v[i], -3000, &p->v[i + 12]))
            mask |= 0x1000 << i;
    }

    if (mask & 0xF00) {
        SetRotMatrix(&p->projection);
        SetTransMatrix(&p->projection);
        projectTerrainPlanePoint(&p->v[8], &screen[0]);
        projectTerrainPlanePoint(&p->v[9], &screen[1]);
        projectTerrainPlanePoint(&p->v[10], &screen[2]);
        projectTerrainPlanePoint(&p->v[11], &screen[3]);
        p->v[16].vx = screen[0].vx;
        p->v[16].vy = 0;
        p->v[16].vz = screen[0].vy;
        p->v[17].vx = screen[1].vx;
        p->v[17].vy = 0;
        p->v[17].vz = screen[1].vy;
        p->v[18].vx = screen[2].vx;
        p->v[18].vy = 0;
        p->v[18].vz = screen[2].vy;
        p->v[19].vx = screen[3].vx;
        p->v[19].vy = 0;
        p->v[19].vz = screen[3].vy;
    }
    if (mask & 0xF000) {
        SetRotMatrix(&p->projection);
        SetTransMatrix(&p->projection);
        projectTerrainPlanePoint(&p->v[12], &screen[4]);
        projectTerrainPlanePoint(&p->v[13], &screen[5]);
        projectTerrainPlanePoint(&p->v[14], &screen[6]);
        projectTerrainPlanePoint(&p->v[15], &screen[7]);
        p->v[20].vx = screen[4].vx;
        p->v[20].vy = 0;
        p->v[20].vz = screen[4].vy;
        p->v[21].vx = screen[5].vx;
        p->v[21].vy = 0;
        p->v[21].vz = screen[5].vy;
        p->v[22].vx = screen[6].vx;
        p->v[22].vy = 0;
        p->v[22].vz = screen[6].vy;
        p->v[23].vx = screen[7].vx;
        p->v[23].vy = 0;
        p->v[23].vz = screen[7].vy;
    }
    if (below && !(mask & 0xFF00))
        return;

    p->corners[0].vx = -32768;
    p->corners[0].vy = -pos.vy;
    p->corners[0].vz = 32767;
    p->corners[1].vx = 32767;
    p->corners[1].vy = -pos.vy;
    p->corners[1].vz = 32767;
    p->corners[2].vx = -32768;
    p->corners[2].vy = -pos.vy - 3000;
    p->corners[2].vz = 32767;
    p->corners[3].vx = 32767;
    p->corners[3].vy = -pos.vy - 3000;
    p->corners[3].vz = 32767;
    SetRotMatrix(&p->inv);
    RotTransPers(&p->corners[0], (int *)&p->clip[0], &depth, &flag);
    RotTransPers(&p->corners[1], (int *)&p->clip[1], &depth, &flag);
    RotTransPers(&p->corners[2], (int *)&p->clip[2], &depth, &flag);
    RotTransPers(&p->corners[3], (int *)&p->clip[3], &depth, &flag);
    SetRotMatrix(&p->rot);
    if (clipCenteredScreenSegment((s32 *)&p->clip[0], (s32 *)&p->clip[1], view->w >> 1, view->h >> 1)) {
        p->clip[1].vz = p->clip[0].vz = 32767;
        unprojectTerrainEndpoint(&p->clip[0], &p->v[4], origin, distance);
        unprojectTerrainEndpoint(&p->clip[1], &p->v[5], origin, distance);
        mask |= 0x30;
        selected |= 0x18;
        p->indices[3] = 4;
        p->indices[4] = 5;
    }
    if (clipCenteredScreenSegment((s32 *)&p->clip[2], (s32 *)&p->clip[3], view->w >> 1, view->h >> 1)) {
        p->clip[3].vz = p->clip[2].vz = 32767;
        unprojectTerrainEndpoint(&p->clip[2], &p->v[6], origin, distance);
        unprojectTerrainEndpoint(&p->clip[3], &p->v[7], origin, distance);
        mask |= 0xC0;
        if ((~selected & 8) || ((selected & 8) && p->v[6].vx < p->v[4].vx)) {
            p->indices[3] = 6;
            selected |= 8;
        }
        if ((~selected & 16) || ((selected & 16) && p->v[7].vx > p->v[5].vx)) {
            p->indices[4] = 7;
            selected |= 16;
        }
    }

    i = 0;
    if (below) {
        if ((mask & 0xF00) == 0xF00 || ((mask & 0xF000) == 0xF000 && origin->vy != 0))
            i = 1;
    } else if ((mask & 0xF00) == 0xF00 || ((mask & 0xF000) == 0xF000 && origin->vy != -3000)) {
        i = 1;
    }

    /* An incomplete plane needs the clipped endpoints as well. */
    if (!i) {
        s32 right, left;
        remaining = 0;
        if (below) {
            s32 leftCorner, rightCorner;
            s32 nearIndex;
            s32 n;
            selected &= ~1;
            n = 0;
            for (; i < 4; i++) {
                if (mask & (0x1000 << i)) {
                    remaining = i + 12;
                    scratch.ids[n] = remaining;
                    COPY_TERRAIN_XYZ(&p->candidates[n], p->v[i + 12]);
                    n++;
                }
            }
            switch (n) {
            case 1:
                if (selected & 8) selected &= ~4;
                if (selected & 16) selected &= ~32;
                selected |= 1;
                p->indices[0] = scratch.ids[0];
                break;
            case 2:
                right = findMaxXIndex(&p->candidates[0], 2);
                left = findMinXIndex(&p->candidates[0], 2);
                p->indices[1] = scratch.ids[left];
                p->indices[6] = scratch.ids[right];
                selected |= 0x42;
                break;
            case 3: {
                right = findMaxXIndex(&p->candidates[0], 3);
                left = findMinXIndex(&p->candidates[0], 3);
                p->indices[1] = scratch.ids[left];
                p->indices[6] = scratch.ids[right];
                selected |= 0x42;
                available = 7 & ~(1 << right);
                available &= ~(1 << left);
                for (i = 0; i < 3; i++) {
                    bit = 1 << i;
                    if (available & bit) {
                        remaining = i;
                        break;
                    }
                }
                p->indices[0] = scratch.ids[remaining];
                selected |= 1;
                if (mask & (0x100 << (scratch.ids[left] - 12))) {
                    p->indices[2] = scratch.ids[left] - 4;
                    selected |= 4;
                }
                if (mask & (0x100 << (scratch.ids[right] - 12))) {
                    p->indices[5] = scratch.ids[right] - 4;
                    selected |= 32;
                }
                break;
            }
            /* Retained from the original switch. When Y < -3000, a full
             * set of four hits takes the complete-plane path above. */
            case 4: {
                s32 diff;
                right = findMaxXIndex(&p->candidates[0], 4);
                left = findMinXIndex(&p->candidates[0], 4);
                n = 0;
                available = 15 & ~(1 << right);
                available &= ~(1 << left);
                for (i = 0; i < 4; i++) {
                    bit = 1 << i;
                    if (available & bit)
                        rest[n++] = i;
                }
                diff = left - right;

                if ((diff < 0 ? -diff : diff) == 2) {
                    nearIndex = p->candidates[rest[0]].vz > p->candidates[rest[1]].vz;
                    available = nearIndex ^ 1;
                    order[0] = scratch.ids[rest[nearIndex]];
                    order[1] = scratch.ids[left];
                    order[2] = scratch.ids[rest[available]];
                    order[3] = scratch.ids[right];
                } else {
                    leftIndex = p->candidates[rest[0]].vx > p->candidates[rest[1]].vx;
                    available = leftIndex ^ 1;
                    rightCorner = rest[available];
                    leftCorner = rest[leftIndex];
                    if (p->v[right].vz > p->v[rightCorner].vz) {
                        order[0] = leftCorner;
                        order[1] = left;
                        order[2] = right;
                        order[3] = rightCorner;
                    } else {
                        order[0] = left;
                        order[1] = leftCorner;
                        order[2] = rightCorner;
                        order[3] = right;
                    }
                }
                p->indices[1] = scratch.ids[order[0]];
                if (mask & (0x100 << order[0])) p->indices[1] -= 4;
                p->indices[2] = scratch.ids[order[1]];
                if (mask & (0x100 << order[1])) p->indices[2] -= 4;
                p->indices[5] = scratch.ids[order[2]];
                if (mask & (0x100 << order[2])) p->indices[5] -= 4;
                p->indices[6] = scratch.ids[order[3]];
                if (mask & (0x100 << order[3])) p->indices[6] -= 4;
                selected |= 0x66;
                selected &= ~0x18;
                if (mask & (0x100 << p->indices[2])) p->indices[2] += 8;
                if (mask & (0x100 << p->indices[5])) p->indices[5] += 8;
                break;
            }
            }
        } else {
            n = 0;
            for (; i < 4; i++) {
                if (mask & (0x100 << i)) {
                    active[n] = p->v[i + 8];
                    scratch.ids[n++] = i + 8;
                }
            }
            if (n >= 3) {
                s32 left;
                left = findMinXIndex(active, n);
                right = findMaxXIndex(active, n);
                p->indices[2] = scratch.ids[left];
                p->indices[5] = scratch.ids[right];
            }
        }
    } else {
        s32 leftIndex, nearIndex, available;

        planes = left = right = 0;
        if ((mask & 0xF000) == 0xF000) {
            left = findMinXIndex(&p->v[12], 4);
            right = findMaxXIndex(&p->v[12], 4);
            planes = 2;
        }
        if ((mask & 0xF00) == 0xF00) {
            left = findMinXIndex(&p->v[8], 4);
            right = findMaxXIndex(&p->v[8], 4);
            planes |= 1;
        }
        n = 0;
        available = 15 & ~(1 << right);
        available &= ~(1 << left);
        for (i = 0; i < 4; i++) {
            bit = 1 << i;
            if (available & bit)
                order[n++] = i;
        }
        diff = left - right;

        if ((diff < 0 ? -diff : diff) == 2) {
            nearIndex = p->v[order[0]].vz > p->v[order[1]].vz;
            available = nearIndex ^ 1;
            scratch.ids[0] = order[nearIndex];
            scratch.ids[1] = left;
            scratch.ids[2] = order[available];
            scratch.ids[3] = right;
            opposite = 1;
        } else {
            leftIndex = p->v[order[0]].vx > p->v[order[1]].vx;
            available = leftIndex ^ 1;
            rightCorner = order[available];
            leftCorner = order[leftIndex];
            opposite = 0;
            if (p->v[right].vz > p->v[rightCorner].vz) {
                scratch.ids[0] = leftCorner;
                scratch.ids[1] = left;
                scratch.ids[2] = right;
                scratch.ids[3] = rightCorner;
            } else {
                scratch.ids[0] = left;
                scratch.ids[1] = leftCorner;
                scratch.ids[2] = rightCorner;
                scratch.ids[3] = right;
            }
        }
        if (testTerrainOriginSides(p->v, 4)) {
            if (below) {
                for (i = 0; i < 4; i++) {
                    if (mask & (0x100 << scratch.ids[i]))
                        p->indices[i] = scratch.ids[i] + 8;
                    else
                        p->indices[i] = scratch.ids[i];
                }
            } else if (grid->rotation.vx > 0) {
                for (i = 0; i < 4; i++)
                    p->indices[i] = scratch.ids[i] + 12;
            } else {
                for (i = 0; i < 4; i++)
                    p->indices[i] = scratch.ids[i] + 8;
            }
            selected = 15;
        } else if (below || origin->vy == -3000) {
            selected = 15;
            if (opposite) {
                p->indices[0] = scratch.ids[0] + 12;
                p->indices[1] = scratch.ids[1] + 8;
                p->indices[2] = scratch.ids[2] + 8;
                p->indices[3] = scratch.ids[3] + 8;
            } else {
                p->indices[0] = scratch.ids[0] + 12;
                p->indices[1] = scratch.ids[0] + 8;
                p->indices[2] = scratch.ids[1] + 8;
                p->indices[3] = scratch.ids[2] + 8;
                p->indices[4] = scratch.ids[3] + 8;
                p->indices[5] = scratch.ids[3] + 12;
                selected = 63;
            }
        } else if (planes & 2) {
            p->indices[0] = -1;
            p->indices[1] = scratch.ids[0] + 12;
            p->indices[2] = scratch.ids[1] + 12;
            p->indices[3] = scratch.ids[2] + 12;
            p->indices[4] = scratch.ids[3] + 12;
            selected = 31;
        } else {
            p->indices[0] = -1;
            p->indices[1] = scratch.ids[0] + 8;
            p->indices[2] = scratch.ids[1] + 8;
            p->indices[3] = scratch.ids[2] + 8;
            p->indices[4] = scratch.ids[3] + 8;
            selected = 31;
        }
    }

    /* Restore yaw and find the lower bounds of the selected vertices. */
    p->corners[0].vx = 0;
    p->corners[0].vy = rotation->vy;
    p->corners[0].vz = 0;
    RotMatrixYXZ(p->corners, &p->rot);
    SetRotMatrix(&p->rot);
    minZ = minX = 0x7FFFFFFF;
    for (i = 0; i < 7; i++) {
        s32 n, id;
        bit = 1 << i;
        if (selected & bit) {
            n = grid->count;
            id = p->indices[i];
            if (id >= 0) {
                COPY_TERRAIN_XYZ(&scratch.tmp, p->v[id]);
                ApplyRotMatrixLV(&scratch.tmp, &p->candidates[0]);
                points[n].vx = p->candidates[0].vx;
                points[n].vz = p->candidates[0].vz;
            } else {
                points[n].vx = points[n].vz = 0;
            }
            if (points[n].vx < minX) minX = points[n].vx;
            if (points[n].vz < minZ) minZ = points[n].vz;
            grid->count = n + 1;
        }
    }

    /* The original clamps the entire vector, including an unwritten Y.
     * Only X and Z are copied to the grid. */
    for (i = 0; i < grid->count; i++) {
        points[i].vx -= 0x8000;
        points[i].vx -= minX;
        points[i].vz -= 0x8000;
        points[i].vz -= minZ;
        CLAMP_TERRAIN_AXIS(&points[i], vx);
        CLAMP_TERRAIN_AXIS(&points[i], vy);
        CLAMP_TERRAIN_AXIS(&points[i], vz);
        grid->points[i].vx = points[i].vx;
        grid->points[i].vy = points[i].vz;
    }
    terrainFootprintMinX = minX;
    terrainFootprintMinZ = minZ;
}

#undef CLAMP_TERRAIN_AXIS
#undef COPY_TERRAIN_XYZ

const char terrainGridErrorFormat[] = "Error test_makegrid: nx(%d),ny(%d)\n";

/* DVECTOR.vy carries Z. Preserve the PSX stack layout here. Aligned
 * edges can index across work arrays and the R3000 uses only the low
 * five bits of a variable shift count, including a count of -1. */
typedef struct {
    s32 unused[32];
    u32 mask[32];
    s32 rows[32];
    s32 x1[7];
    s32 y1[7];
    s32 x0[7];
    s32 y0[7];
    DVECTOR min;
    DVECTOR max;
    DVECTOR lo;
    DVECTOR hi;
    DVECTOR org[14];
    DVECTOR p;
    char pad23C[4];
} GridWork;

static inline void clearGridBounds(TerrainGrid *grid)
{
    grid->startX = 0;
    grid->startZ = 0;
    grid->endX = 0;
    grid->endZ = 0;
    grid->width = 0;
    grid->height = 0;
}

void rasterizeTerrainGrid(TerrainGrid *grid)
{
    GridWork work;
    GridWork *w;
    DVECTOR *pts;
    DVECTOR *p;
    s32 n;
    s32 nx;
    s32 ny;
    s32 hiX;
    s32 loX;
    s32 i;
    s32 x;
    s32 y;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    u32 bits;
    s32 row;
    s32 prev;
    s32 m;
    s32 side;
    u32 bit;
    s32 k;
    s32 scan, xmax, ymax;

    w = &work;
    n = grid->count;
    if (n == 0) {
        clearGridBounds(grid);
        /* Copy the old word at frame +0x90 before the workspace is cleared.
         * This preserves its representation without assigning a mask value. */
        for (i = 0; i < 1; ++i)
            memcpy(&grid->masks[i], &w->mask[i], sizeof(grid->masks[i]));
        return;
    }
    pts = grid->points;
    for (i = 0; i < 32; i++) {
        w->mask[i] = 0;
        w->unused[i] = -1;
    }
    w->min.vx = w->min.vy = 0x7FFF;
    w->max.vx = w->max.vy = -0x8000;
    for (i = 0, p = pts; i < n; i++, p++) {
        if (p->vx > w->max.vx) {
            w->max.vx = p->vx;
        }
        if (p->vy > w->max.vy) {
            w->max.vy = p->vy;
        }
        if (p->vx < w->min.vx) {
            w->min.vx = p->vx;
        }
        if (p->vy < w->min.vy) {
            w->min.vy = p->vy;
        }
    }
    /* Round outward to 2048-unit tile boundaries before taking differences. */
    w->lo.vx = w->min.vx & ~0x7FF;
    w->lo.vy = w->min.vy & ~0x7FF;
    w->hi.vx = (w->max.vx + 0x7FF) & ~0x7FF;
    w->hi.vy = (w->max.vy + 0x7FF) & ~0x7FF;
    hiX = w->hi.vx;
    loX = w->lo.vx;
    nx = hiX - loX;
    nx >>= 11;
    ny = w->hi.vy - w->lo.vy;
    /* FAKE(asm): keep high X live in a1 through the width subtraction. */
    __asm__ volatile("" : : "r"(hiX));
    ny >>= 11;
    if (nx < 0 || ny < 0 || nx >= 32 || ny >= 32) {
        printf(terrainGridErrorFormat, nx, ny);
        clearGridBounds(grid);
        return;
    }
    for (i = 0; i < n; i++) {
        DVECTOR *p0 = &pts[i % n];
        DVECTOR *p1 = &pts[(i + 1) % n];
        s32 xmin, ymin;

        /* The first X sample dies before the upper Z bound is needed. */
        ymax = p0->vx;
        if (ymax > p1->vx) {
            xmax = ymax;
            xmin = p1->vx;
        } else {
            xmax = p1->vx;
            xmin = ymax;
        }
        y = p0->vy;
        if (y > p1->vy) {
            ymax = y;
            ymin = p1->vy;
        } else {
            ymax = p1->vy;
            ymin = y;
        }
        xmin &= ~0x7FF;
        ymin &= ~0x7FF;
        xmax = (xmax + 0x7FF) & ~0x7FF;
        ymax = (ymax + 0x7FF) & ~0x7FF;
        xmax -= xmin;
        ymax -= ymin;
        xmax >>= 11;
        ymax >>= 11;
        w->org[i].vx = xmin;
        w->org[i].vy = ymin;
        w->x0[i] = (xmin - w->lo.vx) >> 11;
        w->y0[i] = (ymin - w->lo.vy) >> 11;
        w->x1[i] = w->x0[i] + xmax;
        w->y1[i] = w->y0[i] + ymax;
    }
    for (i = 0; i < n; i++) {
        DVECTOR *p0 = &pts[i % n];
        DVECTOR *p1 = &pts[(i + 1) % n];

        gte_mtc2(*(s32 *)p0, 12);
        gte_mtc2(*(s32 *)p1, 13);
        x0 = w->x0[i];
        x1 = w->x1[i];
        y0 = w->y0[i];
        y1 = w->y1[i];
        w->p.vy = w->org[i].vy;
        for (y = y0; y <= y1; y++) {
            x = x0;
            w->p.vx = w->org[i].vx;
            bits = 0;
            gte_mtc2(*(s32 *)&w->p, 14);
            for (; x <= x1; x++) {
                gte_nclip_b();
                w->p.vx += 0x800;
                gte_mfc2_n(side, 24);
                if (side > 0) {
                    bits |= 1u << x;
                }
                gte_mtc2(*(s32 *)&w->p, 14);
            }
            w->rows[y] = ~bits;
            w->p.vy += 0x800;
        }
        for (y = y0 + 1; y < y1; y++) {
            x = x0 + 1;
            row = w->rows[y];
            for (; x < x1; x++) {
                if (((row >> (x - 1)) ^ (row >> x)) & 1) {
                    w->mask[y - 1] |= 1u << (x - 1);
                    w->mask[y] |= 1u << (x - 1);
                    break;
                }
            }
        }
        for (x = x0 + 1; x < x1; x++) {
            row = w->rows[y0];
            bit = 1u << x;
            for (y = y0 + 1; y < y1; y++) {
                prev = row;
                row = w->rows[y];
                if ((prev ^ row) & bit) {
                    w->mask[y - 1] |= 3u << (x - 1);
                    break;
                }
            }
        }
        if (x1 - x0 >= 2) {
            for (x = x0 + 1; x < x1; x++) {
                u32 column = 1u << x;
                if ((w->rows[y1 - 1] ^ w->rows[y1]) & column) {
                    w->mask[y1 - 1] |= 3u << (x - 1);
                }
            }
        } else {
            w->mask[y1 - 1] |= 1u << x0;
        }
        x = x1;
        if (y1 - y0 >= 2) {
            for (k = y0 + 1; k < y1; k++) {
                s32 last = w->rows[k];
                if (((last >> (x1 - 1)) ^ (last >> x)) & 1) {
                    w->mask[k - 1] |= 1u << (x1 - 1);
                    w->mask[k] |= 1u << (x1 - 1);
                }
            }
        } else {
            w->mask[y0] |= 1u << (x1 - 1);
        }
    }
    for (k = 0; k < ny; k++) {
        m = 1;
        row = w->mask[k];
        for (scan = 0; scan < nx; scan++) {
            if (m & row) {
                w->rows[k] = m >> 1;
                break;
            }
            m |= (u32)m << 1;
        }
    }
    for (k = 0; k < ny; k++) {
        s32 value;
        scan = 0x80000000;
        value = w->mask[k];
        for (m = 31; m >= 0; m--) {
            if (scan & value) {
                w->mask[k] = ~(w->rows[k] | ((u32)scan << 1));
                break;
            }
            scan |= scan >> 1;
        }
    }
    /* The end coordinates at +0x50 and +0x54 are exclusive. */
    grid->startX = w->lo.vx >> 11;
    grid->startZ = w->lo.vy >> 11;
    grid->endX = w->hi.vx >> 11;
    grid->endZ = w->hi.vy >> 11;
    grid->width = nx;
    grid->height = ny;
    for (i = 0; i < ny; ++i)
        grid->masks[i] = w->mask[i];
}

/* Minimum X and Z of the projected points, set by projectTerrainFootprint. */
s32 terrainFootprintMinX;
s32 terrainFootprintMinZ;

void placeTerrainGrid(TerrainGrid *grid)
{
    s32 i;
    s32 x, z, px, pz;

    x = grid->position.vx + (terrainFootprintMinX + 0x8000);
    z = grid->position.vz + (terrainFootprintMinZ + 0x8000);
    grid->tileX = (x >> 11) + 128;
    grid->tileZ = (z >> 11) + 128;
    x &= 0x7FF;
    z &= 0x7FF;
    grid->offsetX = x - 1024;
    grid->offsetZ = z - 1024;
    for (i = 0; i < grid->count; i++) {
        px = grid->points[i].vx + x;
        pz = grid->points[i].vy + z;
        px = px < -32768 ? -32768 : px > 30719 ? 30719 : px;
        pz = pz < -32768 ? -32768 : pz > 30719 ? 30719 : pz;
        grid->points[i].vx = px;
        grid->points[i].vy = pz;
    }
}

void buildTerrainVisibilityGrid(VECTOR *position, SVECTOR *rotation, RECT *view, TerrainGrid *grid)
{
    int i;

    projectTerrainFootprint(view, position, rotation, grid);
    for (i = 0; i < grid->count; i++) {
        grid->vertices[i].vx = grid->points[i].vx;
        grid->vertices[i].vy = -grid->position.vy;
        grid->vertices[i].vz = grid->points[i].vy;
    }
    placeTerrainGrid(grid);
    rasterizeTerrainGrid(grid);
}

/* A terrain vertex as the triangle writers take it: the model position, the
   texture coordinate and the colour word. */

u_long *drawNearTerrainQuad(s32 *quad, TerrainDraw *draw);

/* Sets the translation to the rotated origin and, unless that is beyond the
   far limit, projects the vertex list three at a time into 16-byte points.
   Returns the last triple written, or 0. */
TerrainPoint *projectTerrainPointTriples(s32 *list, SVECTOR *origin, TerrainPoint *points)
{
    int x;
    int y;
    int z;
    int n;
    unsigned long out;

    gte_ldv0(origin);
    gte_rtv0tr();
    n = list[0];
    out = (unsigned long)points - TERRAIN_TRIPLE_BYTES;
    list++;
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_ctc2(x, 5);
    gte_mfc2(z, 27);
    gte_ctc2(y, 6);
    gte_ctc2(z, 7);
    if (z > 0x7000) {
        return 0;
    }
    do {
        int v;
        int u;

        gte_lwc2o(list, 0, 0);
        gte_lwc2o(list, 2, 4);
        gte_lwc2o(list, 4, 8);
        v = list[3];
        u = v;
        gte_lwc2o(list, 5, 16);
        gte_mtc2(u, 1);
        u = v >> 16;
        gte_mtc2(u, 3);
        gte_rtpt();
        list += 5;
        n -= 3;
        out += TERRAIN_TRIPLE_BYTES;
        gte_swc2o(out, 12, 0);
        gte_swc2o(out, 17, 4);
        gte_swc2o(out, 8, 8);
        gte_swc2o(out, 13, 0x10);
        gte_swc2o(out, 18, 0x14);
        gte_swc2o(out, 8, 0x18);
        gte_swc2o(out, 14, 0x20);
        gte_swc2o(out, 19, 0x24);
        gte_swc2o(out, 8, 0x28);
    } while (n > 0);
    return (TerrainPoint *)out;
}

void drawTerrainCellList(TerrainEntry *cell, TerrainCell **models, TerrainDraw *s)
{
    u32 flags;
    u32 f;
    TerrainCell *m;
    unsigned long out;
    TerrainPoint *pts;
    int row;
    s32 *list;
    s32 *p;
    int n;
    s32 corner;
    int tx;
    int ty;
    int tz;
    int x;
    int y;
    int z;
    u32 w;
    int c;
    u32 h;

    gte_ldfc123(0x830);
    for (; flags = cell->flags, f = flags, ~flags & 0x200000; cell++) {
        m = models[flags & 0x1FF];
        gte_SetTransVector(s->trans);
        gte_ldv0(cell);
        if (flags & 0x400000) {
            s32 *t = s->rowA;
            s32 *u = s->rowB;
            s->rowB = t;
            s->rowA = u;
        }
        gte_rtv0tr_b();
        out = (unsigned long)s->points - TERRAIN_TRIPLE_BYTES;
        pts = s->points;
        row = (flags >> 16) & 0x1F;
        list = m->verts;
        corner = pts[3].sxy;
        p = list + 1;
        n = list[0];
        gte_mfc2(tx, 25);
        gte_mfc2(ty, 26);
        gte_ctc2(tx, 5);
        gte_mfc2(tz, 27);
        gte_ctc2(ty, 6);
        gte_ctc2(tz, 7);
        if (tz > 0x7000) {
            gte_lwc2o(p, 0, 0x14);
            gte_lwc2o(p, 1, 0x20);
            gte_rtps();
            gte_swc2o(pts, 14, 0x30);
            s->rowB[row] = pts[3].sxy;
            continue;
        }
        x = p[0];
        y = p[1];
        z = p[2];
        w = p[3];
        c = p[4];
        h = w >> 16;
        do {
            gte_mtc2(x, 0);
            gte_mtc2(y, 2);
            gte_mtc2(z, 4);
            gte_mtc2(w, 1);
            gte_mtc2(h, 3);
            gte_mtc2(c, 5);
            p += 5;
            gte_rtpt_b();
            n -= 3;
            out += TERRAIN_TRIPLE_BYTES;
            x = p[0];
            y = p[1];
            z = p[2];
            w = p[3];
            c = p[4];
            h = w >> 16;
            gte_stsxyzp3(out);
        } while (n > 0);
        f ^= f & (f << 16);
        if (f & 0x08000000) {
            pts[2].sxy = corner;
        }
        if (f & 0x02000000) {
            corner = s->rowA[row - 1];
            pts[0].sxy = corner;
        }
        if (f & 0x04000000) {
            corner = s->rowA[row];
            pts[1].sxy = corner;
        }
        s->rowB[row] = pts[3].sxy;
        s->verts = m->verts + 1;
        s->list = m->gt4;
        emitTerrainGouraudTexturedQuads(s);
        s->list = m->ft4;
        emitTerrainFlatTexturedQuads(s);
    }
}
