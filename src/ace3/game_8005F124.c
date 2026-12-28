#include "common.h"
#include "psyq/string.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"
#include "ace3/terrain_draw.h"

/* The index of the newest of the 32 saved points, and of the one drawn. */
static u8 savedPointIndices[2];

/* The two display buffers allocated by initAvionicsHudPackets each occupy 0x9D4 bytes. */
typedef struct {
    DR_TPAGE page;
    POLY_F4 quads[16];
    POLY_G3 triangles[4];
    POLY_FT4 textured[12];
    LINE_F2 lines[64];
    LINE_G2 gradients[8];
    LINE_G4 path[1];
    SPRT sprites[8];
    SPRT icon;
    POLY_FT3 arrows[4];
} AviPackets;

typedef struct {
    AviPackets *buffers[2];
    s32 quads, triangles, textured, lines, gradients, path, sprites, icon;
} AviDisplay;

static AviDisplay *aviDisplay;
static AviPackets *aviPackets;
extern AxisFilter *flightAxisFilter;
extern ParticlePools *particlePools;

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

void projectTerrainPlanePoint(VECTOR *arg0, DVECTOR *out)
{
    VECTOR v;
    long ofx;
    long ofy;
    s32 h = func_800A70E8();

    ReadGeomOffset(&ofx, &ofy);
    ApplyRotMatrixLV(arg0, &v);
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

int printf(const char *fmt, ...);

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
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 uv;
    s32 rgb;
} TerrainVertex;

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

void emitTerrainGouraudTexturedQuads(TerrainDraw *s);
void emitTerrainFlatTexturedQuads(TerrainDraw *s);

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

/* Textured quads (POLY_FT4) of one terrain block, from nine-word records. A
   far quad is drawn as it is, depth-cued by its first corner; a near one goes
   to the subdivider. */
void emitTerrainFlatTexturedQuads(TerrainDraw *s)
{
    int i;
    TerrainPoint *points;
    u_long *out;
    u_long *ot;
    int n;
    s32 *rec;
    s32 *quad;
    u_int w;
    TerrainPoint *p0;
    TerrainPoint *p1;
    TerrainPoint *p2;
    TerrainPoint *p3;
    int idx;
    int c;
    int z;
    int z2;
    int op;
    u_long *link;

    i = 0;
    points = s->points;
    rec = s->list + 1;
    out = (u_long *)s->prim;
    ot = s->ot;
    n = s->list[0];
    for (; i < n; i++, rec += 9) {
        w = rec[4];
        idx = w & 0xFF;
        w >>= 8;
        p0 = &points[idx];
        idx = w & 0xFF;
        w >>= 8;
        p1 = &points[idx];
        idx = w & 0xFF;
        w >>= 8;
        p2 = &points[idx];
        p3 = &points[w];
        w = p0->sxy;
        gte_lwc2o(p1, 13, 0);
        gte_lwc2o(p2, 14, 0);
        gte_mtc2(w, 12);
        idx = p3->sxy;
        gte_nop();
        gte_nclip_b();
        z2 = p1->sz;
        if (z2 < p0->sz) {
            z2 = p0->sz;
        }
        z = p3->sz;
        if (z < p2->sz) {
            z = p2->sz;
        }
        if (z < z2) {
            z = z2;
        }
        gte_mfc2(op, 24);
        gte_mtc2(idx, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        if ((u_int)(z - 0x79) >= 0x777F) {
            continue;
        }
        z >>= 3;
        if (z >= 0x38F) {
            gte_lwc2o(p0, 8, 8);
            gte_lwc2o(rec, 6, 0x20);
            link = (u_long *)((int)ot + z * 4);
            out[2] = w;
            out[0] = *link | 0x09000000;
            *link = (u_long)out << 8 >> 8;
            gte_nop();
            gte_dpcs_b();
            w = rec[7];
            idx = rec[5];
            z = rec[6];
            out[7] = w;
            w >>= 16;
            out[3] = idx;
            out[5] = z;
            out[9] = w;
            gte_swc2o(out, 22, 4);
            gte_swc2o(out, 13, 0x10);
            gte_swc2o(out, 14, 0x18);
            gte_swc2o(out, 12, 0x20);
            out += 10;
        } else {
            quad = s->quad;
            s->otz = z;
            s->quad[0] = rec[0];
            w = rec[2];
            idx = rec[3];
            quad[2] = w;
            quad[3] = idx;
            w = rec[5];
            idx = rec[6];
            z = rec[7];
            quad[7] = z;
            quad[5] = w;
            quad[6] = idx;
            c = (rec[8] & 0xFFFFFF) | 0x3C000000;
            quad[8] = c;
            quad[9] = c;
            quad[10] = c;
            quad[11] = c;
            s->prim = (POLY_GT3 *)out;
            out = drawNearTerrainQuad(quad, s);
        }
    }
    s->prim = (POLY_GT3 *)out;
}

void emitTerrainGouraudTexturedQuads(TerrainDraw *s)
{
    int i;
    TerrainPoint *verts;
    u_long *out;
    u_long *ot;
    int n;
    s32 *rec;
    u_int w;
    TerrainPoint *p0;
    TerrainPoint *p1;
    TerrainPoint *p2;
    TerrainPoint *p3;
    int idx;
    int z;
    int z2;
    int op;
    u_long *link;

    i = 0;
    verts = s->points;
    rec = s->list + 1;
    out = (u_long *)s->prim;
    ot = s->ot;
    n = s->list[0];
    for (; i < n; i++, rec += 12) {
        w = rec[4];
        idx = w & 0xFF;
        w >>= 8;
        p0 = &verts[idx];
        idx = w & 0xFF;
        w >>= 8;
        p1 = &verts[idx];
        idx = w & 0xFF;
        w >>= 8;
        p2 = &verts[idx];
        p3 = &verts[w];
        w = p0->sxy;
        gte_lwc2o(p1, 13, 0);
        gte_lwc2o(p2, 14, 0);
        gte_mtc2(w, 12);
        idx = p3->sxy;
        gte_nop();
        gte_nclip_b();
        z2 = p1->sz;
        if (z2 < p0->sz) {
            z2 = p0->sz;
        }
        z = p3->sz;
        if (z < p2->sz) {
            z = p2->sz;
        }
        if (z < z2) {
            z = z2;
        }
        gte_mfc2(op, 24);
        gte_mtc2(idx, 12);
        idx = op; /* FAKE(var): routing the clip result through idx keeps the point indices in the retail registers */
        if (idx <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        if ((u_int)(z - 0x79) >= 0x777F) {
            continue;
        }
        z >>= 3;
        if (z >= 0x38F) {
            gte_lwc2o(p0, 8, 8);
            gte_ldrgb4_rec(rec);
            out[2] = w;
            gte_nop();
            gte_dpct_b();
            link = (u_long *)((int)ot + z * 4);
            out[0] = *link | 0x0C000000;
            *link = (u_long)out << 8 >> 8;
            w = rec[7];
            idx = rec[5];
            z = rec[6];
            gte_swc2o(out, 20, 0x10);
            gte_swc2o(out, 21, 0x1C);
            gte_swc2o(out, 22, 0x28);
            out[3] = idx;
            out[6] = z;
            gte_dpcs_b();
            out[9] = w;
            w >>= 16;
            out[12] = w;
            gte_swc2o(out, 22, 4);
            gte_swc2o(out, 13, 0x14);
            gte_swc2o(out, 14, 0x20);
            gte_swc2o(out, 12, 0x2C);
            out += 13;
        } else {
            s->otz = z;
            s->prim = (POLY_GT3 *)out;
            out = drawNearTerrainQuad(rec, s);
        }
    }
    s->prim = (POLY_GT3 *)out;
}

void averageTerrainVertices(AvgS *dst, AvgS *a, AvgS *b)
{
    dst->x = (a->x + b->x) >> 1;
    dst->y = (a->y + b->y) >> 1;
    dst->z = (a->z + b->z) >> 1;
    dst->rgb = ((a->rgb & (int)0xFEFEFEFF) + (b->rgb & (int)0xFEFEFEFF)) >> 1;
    dst->uv = ((a->uv & (int)0xFEFEFEFF) + (b->uv & (int)0xFEFEFEFF)) >> 1;
}

/* Projects one textured, shaded triangle and links it unless the GTE flags
   an error. */
void emitTerrainEdgeTriangle(TerrainVertex *a, TerrainVertex *b, TerrainVertex *c, TerrainDraw *draw)
{
    int t;
    int u;
    POLY_GT3 *p;
    int flag;

    gte_ldv3(a, b, c);
    t = a->rgb;
    p = draw->prim;
    gte_rtpt_b();
    u = b->rgb;
    *(s32 *)&p->r0 = t;
    *(s32 *)&p->r1 = u;
    t = c->uv;
    u = c->rgb;
    *(u16 *)&p->u2 = t;
    *(s32 *)&p->r2 = u;
    t = a->uv;
    u = b->uv;
    *(u16 *)&p->u0 = t;
    *(u16 *)&p->u1 = u;
    t = draw->clut;
    u = draw->tpage;
    p->code = 0x34;
    p->clut = t;
    p->tpage = u;
    t = draw->otz;
    gte_cfc2_n(flag, 31);
    if (flag >= 0) {
        draw->prim++;
        p->tag = draw->ot[t] | 0x09000000;
        draw->ot[t] = (u_long)p << 8 >> 8;
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 0x14);
        gte_swc2o(p, 14, 0x20);
    }
}

#define COPY(n) \
    child->c[3].w[0] = q->c[n].w[0]; \
    child->c[3].w[1] = q->c[n].w[1]; \
    child->c[3].w[2] = q->c[n].w[2]; \
    *(s32 *)&child->sxy[3] = *(s32 *)&q->sxy[n]; \
    child->sz[3] = q->sz[n]
#define SHIFT() \
    w0 = child->c[2].w[0]; \
    w1 = child->c[2].w[1]; \
    w2 = child->c[2].w[2]; \
    child->c[1].w[0] = w0; \
    child->c[1].w[1] = w1; \
    child->c[1].w[2] = w2

typedef union {
    TerrainVertex v;
    AvgS a;
    s32 w[3];
} QuadCorner;

typedef struct {
    QuadCorner c[4];
    DVECTOR sxy[4];
    s16 sz[4];
} TerrainQuad;

int subdivideTerrainQuad(s32 *quad, TerrainDraw *draw, int level, int flags)
{
    TerrainQuad *q = (TerrainQuad *)quad;
    int clip;
    TerrainQuad *child;
    POLY_GT4 *p;
    int otz;
    int i;
    int in;
    int x;
    int y;
    s16 *sz;
    int t;
    s16 z0;
    s16 z1;
    s32 c0, c1, c2, c3;
    u16 t0, t1, t2, t3;
    s32 s0, s1, s2, s3;
    s32 w0, w1, w2;

    gte_lwc2o(q, 0, 0);
    gte_lwc2o(q, 1, 4);
    gte_lwc2o(q, 2, 12);
    gte_lwc2o(q, 3, 16);
    gte_lwc2o(q, 4, 24);
    gte_lwc2o(q, 5, 28);
    clip = 0;
    child = q + 1;
    gte_rtpt_b();
    p = (POLY_GT4 *)draw->prim;
    otz = draw->otz;
    p->tpage = draw->tpage;
    p->clut = draw->clut;
    gte_stsxy3c(q->sxy);
    for (i = 0; i < 4; i++) {
        in = 0;
        x = q->sxy[i].vx;
        if (x < -0xA0) {
            clip |= 1 << i;
        } else if (x > 0xA0) {
            clip |= 0x10 << i;
        } else {
            in = 1;
        }
        y = q->sxy[i].vy;
        if (y < -RENDER_CENTER_Y) {
            clip |= 0x100 << i;
        } else if (y > RENDER_CENTER_Y) {
            clip |= 0x1000 << i;
        } else {
            in++;
        }
        if (in >= 2) {
            goto visible; /* FAKE(goto): a corner on screen bypasses the four trivial rejection tests */
        }
    }
    if ((clip & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 4) & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 8) & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 12) & 0xF) == 0xF) {
        return 0;
    }
visible:
    gte_mfc2(t, 17);
    gte_sho(t, q->sz, 0);
    gte_mfc2_n(t, 18);
    gte_sho(t, q->sz, 2);
    gte_mfc2_n(t, 19);
    gte_sho(t, q->sz, 4);
    gte_nclip_b();
    z0 = q->sz[1];
    if (q->sz[1] < q->sz[0]) {
        z0 = q->sz[0];
    }
    z1 = q->sz[3];
    if (q->sz[3] < q->sz[2]) {
        z1 = q->sz[2];
    }
    if (z1 < z0) {
        z1 = z0;
    }
    i = z1;
    if (i < 0x1F) {
        return 0;
    }
    gte_mfc2(in, 24);
    gte_lwc2o(&q->sxy[3], 15, 0);
    if (in < 0) {
        in = -in;
    }
    gte_nclip_b();
    gte_mfc2_n(i, 24);
    if (i < 0) {
        i = -i;
    }
    in += i;
    if (in <= 0x13FFE && level >= 4) {
        level = 3;
    }
    if (in < 0x703F && level >= 3) {
        level = 2;
    }
    if (in < 0x307F && level >= 2) {
        level = 1;
    }
    if (in < 0x14FF && level > 0) {
        level = 0;
    }
    level--;
    if (level < 0) {
        if (flags & 1) {
            c0 = q->c[1].v.rgb;
            c1 = q->c[3].v.rgb;
            c2 = q->c[0].v.rgb;
            c3 = q->c[2].v.rgb;
            t0 = q->c[1].v.uv;
            t1 = q->c[3].v.uv;
            t2 = q->c[0].v.uv;
            t3 = q->c[2].v.uv;
            s0 = *(s32 *)&q->sxy[1];
            s1 = *(s32 *)&q->sxy[3];
            s2 = *(s32 *)&q->sxy[0];
            s3 = *(s32 *)&q->sxy[2];
        } else {
            c0 = q->c[0].v.rgb;
            c1 = q->c[1].v.rgb;
            c2 = q->c[2].v.rgb;
            c3 = q->c[3].v.rgb;
            t0 = q->c[0].v.uv;
            t1 = q->c[1].v.uv;
            t2 = q->c[2].v.uv;
            t3 = q->c[3].v.uv;
            s0 = *(s32 *)&q->sxy[0];
            s1 = *(s32 *)&q->sxy[1];
            s2 = *(s32 *)&q->sxy[2];
            s3 = *(s32 *)&q->sxy[3];
        }
        *(s32 *)&p->r0 = c0;
        *(s32 *)&p->r1 = c1;
        *(s32 *)&p->r2 = c2;
        *(s32 *)&p->r3 = c3;
        *(u16 *)&p->u0 = t0;
        *(u16 *)&p->u1 = t1;
        *(u16 *)&p->u2 = t2;
        *(u16 *)&p->u3 = t3;
        *(s32 *)&p->x0 = s0;
        *(s32 *)&p->x1 = s1;
        *(s32 *)&p->x2 = s2;
        *(s32 *)&p->x3 = s3;
        p->tag = draw->ot[otz] | 0x0C000000;
        draw->ot[otz] = (u_long)p << 8 >> 8;
        draw->prim = (POLY_GT3 *)((POLY_GT4 *)draw->prim + 1);
        return 1;
    }
    if (flags & 1) {
        averageTerrainVertices(&child->c[0].a, &q->c[0].a, &q->c[3].a);
    } else {
        averageTerrainVertices(&child->c[0].a, &q->c[1].a, &q->c[2].a);
    }
    averageTerrainVertices(&child->c[1].a, &q->c[0].a, &q->c[2].a);
    averageTerrainVertices(&child->c[2].a, &q->c[0].a, &q->c[1].a);
    COPY(0);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags + 2)) {
        emitTerrainEdgeTriangle(&q->c[0].v, &q->c[1].v, &child->c[2].v, draw);
    }
    SHIFT();
    averageTerrainVertices(&child->c[2].a, &q->c[1].a, &q->c[3].a);
    COPY(1);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags + 3)) {
        emitTerrainEdgeTriangle(&q->c[1].v, &q->c[3].v, &child->c[2].v, draw);
    }
    SHIFT();
    averageTerrainVertices(&child->c[2].a, &q->c[2].a, &q->c[3].a);
    COPY(3);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags)) {
        emitTerrainEdgeTriangle(&q->c[3].v, &q->c[2].v, &child->c[2].v, draw);
    }
    SHIFT();
    averageTerrainVertices(&child->c[2].a, &q->c[0].a, &q->c[2].a);
    COPY(2);
    if (subdivideTerrainQuad((s32 *)child, draw, level, flags + 1)) {
        emitTerrainEdgeTriangle(&q->c[2].v, &q->c[0].v, &child->c[2].v, draw);
    }
    return 1;
}

#undef COPY
#undef SHIFT

u_long *drawNearTerrainQuad(s32 *face, TerrainDraw *draw)
{
    char *rec = (char *)face;
    char *s = (char *)draw;
    char *d;
    u_int w;
    char *tbl;
    int a;
    int t;
    int h;

    *(u16 *)(s + 0x268) = *(u16 *)(rec + 0x1A);
    d = s + 0x270;
    *(u16 *)(s + 0x26A) = *(u16 *)(rec + 0x16);
    gte_lwc2o(rec, 6, 0x20);
    gte_lwc2o(rec, 20, 0x24);
    gte_lwc2o(rec, 21, 0x28);
    gte_lwc2o(rec, 22, 0x2C);
    w = *(u_int *)(rec + 0xC);
    tbl = (char *)draw->verts;
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    t = w & 0xFF;
    w >>= 8;
    *(u16 *)(d + 0x1C) = *(u16 *)(tbl + t);
    t = w & 0xFF;
    w >>= 8;
    *(s32 *)(d + 0x18) = a;
    a = *(s32 *)(tbl + t);
    t = *(u16 *)(tbl + w);
    w = *(u_int *)(rec + 8);
    gte_mtc2(a, 0);
    gte_mtc2(t, 1);
    *(s32 *)(d + 0x24) = a;
    *(u16 *)(d + 0x28) = t;
    gte_rtps_b();
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    t = w & 0xFF;
    h = *(u16 *)(tbl + t);
    w >>= 8;
    *(s32 *)(s + 0x270) = a;
    *(u16 *)(d + 4) = h;
    gte_dpct_b();
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    h = *(u16 *)(tbl + w);
    gte_swc2o(d, 20, 0x14);
    gte_swc2o(d, 21, 0x20);
    gte_swc2o(d, 22, 0x2C);
    *(s32 *)(d + 0xC) = a;
    *(u16 *)(d + 0x10) = h;
    gte_dpcs_b();
    a = *(s32 *)(rec + 0x1C);
    w = *(u16 *)(rec + 0x14);
    t = *(u16 *)(rec + 0x18);
    ((TerrainQuad *)d)->c[2].v.uv = a;
    a = (u_int)a >> 16;
    ((TerrainQuad *)d)->c[0].v.uv = w;
    ((TerrainQuad *)d)->c[1].v.uv = t;
    ((TerrainQuad *)d)->c[3].v.uv = a;
    gte_swc2o(d, 22, 8);
    gte_stsxy(s + 0x2AC);
    gte_stszh(s + 0x2B6);
    subdivideTerrainQuad((s32 *)d, draw, 4, 0);
    return (u_long *)draw->prim;
}

typedef struct {
    char pad0[8];
    s16 x, y, z;
    s16 padE;
    TerrainCell *node;
} TerrainRecord;



void drawFarModels(void *arg, SceneDrawScratch *arg1)
{
#define record ((TerrainRecord *)arg)
    TerrainDraw *draw = (TerrainDraw *)arg1;
    TerrainCell *node;
    int *v;
    int *q;
    unsigned long out;
    int n;
    int w0, w1, w2, w3, w4;
    unsigned int hi;
    int x, y, z;

    gte_ctc2(0x830, 21);
    gte_ctc2(0x830, 22);
    gte_ctc2(0x830, 23);
    for (; (node = record->node) != 0; arg = record + 1) {
        x = record->x;
        y = record->y;
        z = record->z;
        gte_ldtr(x, y, z);
        v = node->verts;
        out = (unsigned long)draw->points - TERRAIN_TRIPLE_BYTES;
        q = v + 1;
        n = v[0];
        w0 = v[1];
        w1 = q[1];
        w2 = q[2];
        w3 = q[3];
        w4 = q[4];
        hi = (unsigned int)w3 >> 16;
        do {
            gte_mtc2(w0, 0);
            gte_mtc2(w1, 2);
            gte_mtc2(w2, 4);
            gte_mtc2(w3, 1);
            gte_mtc2(hi, 3);
            gte_mtc2(w4, 5);
            q += 5;
            gte_rtpt_b();
            n -= 3;
            out += TERRAIN_TRIPLE_BYTES;
            w0 = q[0];
            w1 = q[1];
            w2 = q[2];
            w3 = q[3];
            w4 = q[4];
            hi = (unsigned int)w3 >> 16;
            gte_stsxyzp3(out);
        } while (n > 0);
        draw->verts = node->verts + 1;
        draw->list = node->gt4;
        emitTerrainGouraudTexturedQuads(draw);
        draw->list = node->ft4;
        emitTerrainFlatTexturedQuads(draw);
    }
}
#undef record
#undef TERRAIN_TRIPLE_BYTES

void projectVertexTriplesToScreenAndDepth(int *a0, short *a1)
{
    int n;
    short *a3;
    int w;
    int t;

    a3 = a1 - 6;
    a1 += 0x147;
    n = *a0;
    a0 += 1;
    do {
        gte_lwc2o(a0, 0, 0);
        gte_lwc2o(a0, 2, 4);
        gte_lwc2o(a0, 4, 8);
        w = a0[3];
        t = w;
        gte_lwc2o(a0, 5, 16);
        gte_mtc2(t, 1);
        t = w >> 16;
        gte_mtc2(t, 3);
        gte_rtpt();
        a0 += 5;
        n -= 3;
        a3 += 6;
        a1 += 3;
        gte_stsxy3c(a3);
        gte_mfc2_n(w, 17);
        gte_sho(w, a1, 0);
        gte_mfc2_n(w, 18);
        gte_sho(w, a1, 2);
        gte_mfc2_n(w, 19);
        gte_sho(w, a1, 4);
    } while (n > 0);
}

/* Flat textured quads from six-word records. The fourth UV shares a word with the third. */
int *emitProjectedFlatTexturedQuads(int *list, int *xy, int *words, int *table, int shift)
{
    int *out;
    int i;
    int *rec;
    int n;
    short *z;
    unsigned int indices;
    int i0, i1, i2;
    int xy0;
    int op;
    int depth;
    int *ot;

    out = words;
    i = 0;
    n = *list++;
    rec = list;
    z = (short *)(xy + 165);
    for (; i < n; i++, rec += 6) {
        indices = rec[1];
        i0 = indices & 0xFF;
        indices >>= 8;
        i1 = indices & 0xFF;
        xy0 = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        indices >>= 8;
        i2 = indices & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        indices >>= 8;
        gte_mtc2(xy0, 12);
        depth = xy[indices];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(depth, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        depth = (z[i0] + z[i1] + z[i2] + z[indices]) >> 2;
        depth >>= shift;
        if ((unsigned int)(depth - 0x10) >= 0x77E8) {
            continue;
        }
        ot = (int *)((depth >> 3) * 4 + (unsigned long)table);
        out[0] = *ot | 0x09000000;
        *ot = (u32)(unsigned long)out << 8 >> 8;
        words[1] = rec[2];
        words[2] = xy0;
        words[3] = rec[3];
        gte_swc2o(out, 13, 0x10);
        words[5] = rec[4];
        gte_swc2o(out, 14, 0x18);
        xy0 = rec[5];
        words[7] = xy0;
        xy0 = (unsigned int)xy0 >> 16;
        gte_swc2o(out, 12, 0x20);
        words[9] = xy0;
        words += 10;
        out += 10;
    }
    return out;
}

/* Gouraud textured quads from nine-word records. Test both windings before rejection. */
int *emitProjectedGouraudTexturedQuads(int *list, int *xy, int *words, int *table, int shift)
{
    int *out;
    int i;
    int *rec;
    int n;
    short *z;
    unsigned int indices;
    int i0, i1, i2;
    int xy0;
    int op;
    int depth;
    int *ot;

    out = words;
    i = 0;
    n = *list++;
    rec = list;
    z = (short *)(xy + 165);
    for (; i < n; i++, rec += 9) {
        indices = rec[1];
        i0 = indices & 0xFF;
        indices >>= 8;
        i1 = indices & 0xFF;
        xy0 = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        indices >>= 8;
        i2 = indices & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        indices >>= 8;
        gte_mtc2(xy0, 12);
        depth = xy[indices];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(depth, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        depth = (z[i0] + z[i1] + z[i2] + z[indices]) >> 2;
        depth >>= shift;
        if ((unsigned int)(depth - 0x1F) >= 0x77D9) {
            continue;
        }
        ot = (int *)((depth >> 3) * 4 + (unsigned long)table);
        out[0] = *ot | 0x0C000000;
        *ot = (u32)(unsigned long)out << 8 >> 8;
        words[1] = rec[2];
        words[2] = xy0;
        words[3] = rec[6];
        words[4] = rec[3];
        gte_swc2o(out, 13, 0x14);
        words[6] = rec[7];
        words[7] = rec[4];
        gte_swc2o(out, 14, 0x20);
        xy0 = rec[8];
        words[9] = xy0;
        xy0 = (unsigned int)xy0 >> 16;
        words[10] = rec[5];
        gte_swc2o(out, 12, 0x2C);
        words[12] = xy0;
        words += 13;
        out += 13;
    }
    return out;
}

/* The projected vertices of one model part and the packet state, as the
   quad and triangle writers below take them: the scratchpad block again
   (SceneDrawScratch), with the vertex list, the depth shift and the two tables
   drawPlainModels fills, and the depth bias and second ordering table of the
   depth-cued writers. */
typedef struct {
    u_long *ot;
    u_long *prim;
    s32 *list;
    s32 shift;
    s32 sxy[165];
    s16 sz[166];
    s32 normalsAddress;
    s16 sceneTicksLow;
    s16 bias;
    u_long *nearOt;
    AxisFilter *filter;
} PartDraw;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PartDraw, filter) == 0x3FC, "part control filter");
_Static_assert(__builtin_offsetof(DrawParts, models) == 0x18, "five part models");
_Static_assert(__builtin_offsetof(DrawParts, setup) == 0x9C, "part setup callback");
#endif


typedef struct {
    int pad0[5];
    int triangles;
    int quads;
} PartNode;

typedef struct {
    int f0;
    int f4;
    int lod;
    int *mesh;
    PartNode *model;
    MATRIX m;
    void (*setup)(void *);
} PartRecord;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PartRecord) == sizeof(DrawPlain) &&
               __builtin_offsetof(PartRecord, lod) == __builtin_offsetof(DrawPlain, lod) &&
               __builtin_offsetof(PartRecord, mesh) == __builtin_offsetof(DrawPlain, mesh) &&
               __builtin_offsetof(PartRecord, model) == __builtin_offsetof(DrawPlain, model) &&
               __builtin_offsetof(PartRecord, m) == __builtin_offsetof(DrawPlain, m) &&
               __builtin_offsetof(PartRecord, setup) == __builtin_offsetof(DrawPlain, setup),
               "plain model draw record");
_Static_assert(sizeof(TerrainRecord) == sizeof(DrawFar) &&
               __builtin_offsetof(TerrainRecord, x) == __builtin_offsetof(DrawFar, x) &&
               __builtin_offsetof(TerrainRecord, y) == __builtin_offsetof(DrawFar, y) &&
               __builtin_offsetof(TerrainRecord, z) == __builtin_offsetof(DrawFar, z) &&
               __builtin_offsetof(TerrainRecord, node) == __builtin_offsetof(DrawFar, model),
               "far model draw record");
_Static_assert(__builtin_offsetof(PartDraw, normalsAddress) == 0x3F0 &&
               __builtin_offsetof(PartDraw, sceneTicksLow) == __builtin_offsetof(SceneDrawScratch, sceneTicksLow),
               "part normals and clock");
#endif

void emitPlainModelTriangles(PartDraw *);
void emitPlainModelQuads(PartDraw *);

void drawPlainModels(void *arg0, SceneDrawScratch *arg1)
{
#define rec ((PartRecord *)arg0)
    int *v;
    int *q;
    int *out;
    short *h;
    int n;
    int w0, w1, w2, w3, w4;
    unsigned int hi;
    int t;

    for (; rec->lod >= 0; arg0 = rec + 1) {
        arg1->lodShift = (void *)rec->lod;
        gte_SetRotMatrix(&rec->m);
        gte_SetTransMatrix(&rec->m);
        if (rec->setup != 0) {
            rec->setup(arg1);
        }
        out = (int *)&arg1->outputCursor;
        v = rec->mesh;
        h = (short *)((char *)arg1 + 0x29E);
        q = v + 1;
        n = v[0];
        w0 = v[1];
        w1 = q[1];
        w2 = q[2];
        w3 = q[3];
        w4 = q[4];
        hi = (unsigned int)w3 >> 16;
        do {
            gte_mtc2(w0, 0);
            gte_mtc2(w1, 2);
            gte_mtc2(w2, 4);
            gte_mtc2(w3, 1);
            gte_mtc2(hi, 3);
            gte_mtc2(w4, 5);
            q += 5;
            gte_rtpt_b();
            n -= 3;
            out += 3;
            h += 3;
            w0 = q[0];
            w1 = q[1];
            w2 = q[2];
            w3 = q[3];
            w4 = q[4];
            hi = (unsigned int)w3 >> 16;
            gte_stsxy3c(out);
            gte_mfc2_n(t, 17);
            gte_sho(t, h, 0);
            gte_mfc2_n(t, 18);
            gte_sho(t, h, 2);
            gte_mfc2_n(t, 19);
            gte_sho(t, h, 4);
        } while (n > 0);
        arg1->polygonList = rec->model->triangles;
        emitPlainModelTriangles((PartDraw *)arg1);
        arg1->polygonList = rec->model->quads;
        emitPlainModelQuads((PartDraw *)arg1);
    }
}
#undef rec

/* Gouraud textured triangles from eight-word records. Use the full MAC0 result for depth. */
void emitPlainModelTriangles(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s32 *rec;
    int n;
    u_long *ot;
    s16 *z;
    u_int w;
    int i0;
    int i1;
    int a;
    int op, depth, slot;
    u_long *link;

    i = 0;
    xy = s->sxy;
    rec = s->list + 1;
    out = s->prim;
    n = s->list[0];
    ot = s->ot;
    z = s->sz;
    words = (s32 *)out;
    for (; i < n; i++, rec += 8) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2_n(op, 24);
        if (op <= 0) {
            continue;
        }
        a = z[i0];
        i0 = z[i1];
        w = z[w];
        gte_mtc2(a, 17);
        gte_mtc2(i0, 18);
        gte_mtc2(w, 19);
        gte_avsz3();
        gte_mfc2(depth, 24);
        slot = depth >> (s->shift + 10);
        if ((u_int)(slot - 0x1F) >= 0x77D9) {
            continue;
        }
        slot = slot >> 3;
        link = ot + slot;
        out[0] = *link | 0x09000000;
        *link = (u32)(unsigned long)out << 8 >> 8;
        a = rec[2];
        i0 = rec[5];
        w = rec[3];
        words[1] = a;
        gte_swc2o(out, 12, 8);
        words[3] = i0;
        words[4] = w;
        a = rec[6];
        i0 = rec[4];
        w = rec[7];
        gte_swc2o(out, 13, 0x14);
        words[6] = a;
        words[7] = i0;
        gte_swc2o(out, 14, 0x20);
        words[9] = w;
        words += 10;
        out += 10;
    }
    s->prim = out;
}

/* Textured, shaded quads (POLY_GT4) from nine-word records: four vertex
   indices in one word, then the colour and texture words of the packet. A
   quad is kept when either of its two triangles faces the screen. */
void emitPlainModelQuads(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s32 *rec;
    int n;
    u_long *ot;
    s16 *z;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int b;
    int c;
    int op;
    u_long *link;

    i = 0;
    xy = s->sxy;
    rec = s->list + 1;
    out = s->prim;
    n = s->list[0];
    ot = s->ot;
    z = s->sz;
    words = (s32 *)out;
    for (; i < n; i++, rec += 9) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        c = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(c, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        c = (z[i0] + z[i1] + z[i2] + z[w]) >> 2;
        c >>= s->shift;
        if ((u_int)(c - 0x1F) >= 0x77D9) {
            continue;
        }
        link = (u_long *)((int)ot + (c >> 3) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        b = rec[2];
        c = rec[6];
        words[2] = a;
        words[1] = b;
        words[3] = c;
        a = rec[3];
        b = rec[7];
        c = rec[4];
        words[4] = a;
        gte_swc2o(out, 13, 0x14);
        words[6] = b;
        words[7] = c;
        gte_swc2o(out, 14, 0x20);
        a = rec[8];
        b = rec[5];
        words[9] = a;
        a = (u_int)a >> 16;
        words[10] = b;
        gte_swc2o(out, 12, 0x2C);
        words[12] = a;
        words += 13;
        out += 13;
    }
    s->prim = out;
}

void emitDepthCuedPartTriangles(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    u_int w;
    int i0;
    int i1;
    int a;
    int op;
    u_long *link;

    i = 0;
    xy = s->sxy;
    z = s->sz;
    rec = s->list + 1;
    out = s->prim;
    ot = s->nearOt;
    n = s->list[0];
    words = (s32 *)out;
    for (; i < n; i++, rec += 8) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2(op, 24);
        gte_nop();
        if (op <= 0) {
            continue;
        }
        a = z[i0];
        i0 = z[w];
        op = z[i1];
        gte_mtc2(a, 17);
        gte_mtc2(op, 18);
        gte_mtc2(i0, 19);
        gte_avsz3();
        gte_mfc2(w, 24);
        i0 = (int)w >> (s->shift + 10);
        w = s->bias;
        op = i0 + 4;
        i0 = op - w;
        if ((u_int)(i0 + 0x4B) >= 0x98) {
            continue;
        }
        link = (u_long *)((int)ot + (i0 >> 2) * 4);
        out[0] = *link | 0x09000000;
        *link = (u_long)out << 8 >> 8;
        gte_swc2o(out, 12, 8);
        gte_swc2o(out, 13, 0x14);
        gte_swc2o(out, 14, 0x20);
        a = rec[2];
        gte_mtc2(a, 6);
        gte_mtc2(a, 20);
        gte_lwc2o(rec, 21, 0xC);
        gte_lwc2o(rec, 22, 0x10);
        gte_nop();
        gte_nop();
        gte_dpct_b();
        words[3] = rec[5];
        words[6] = rec[6];
        words[9] = rec[7];
        gte_swc2o(out, 20, 4);
        gte_swc2o(out, 21, 0x10);
        gte_swc2o(out, 22, 0x1C);
        words += 10;
        out += 10;
    }
    s->prim = out;
}

/* Textured quads (POLY_GT4) with depth-cued colours: the first colour through
   DPCS, the other three through DPCT. Linked into the near table by the
   biased average depth. */
void emitDepthCuedPartQuads(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int d;
    int op;
    u_long *link;
    int bias;
    int sum;

    i = 0;
    xy = s->sxy;
    z = s->sz;
    rec = s->list + 1;
    out = s->prim;
    ot = s->nearOt;
    n = s->list[0];
    words = (s32 *)out;
    for (; i < n; i++, rec += 9) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        d = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(d, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        d = z[i0] + z[i1] + z[i2] + z[w];
        d >>= 2;
        d >>= s->shift;
        bias = s->bias;
        sum = d + 4;
        d = sum - bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        words[2] = a;
        gte_swc2o(out, 13, 0x14);
        gte_swc2o(out, 14, 0x20);
        gte_swc2o(out, 12, 0x2C);
        gte_lwc2o(rec, 6, 8);
        gte_dpcs();
        words[3] = rec[6];
        words[6] = rec[7];
        gte_swc2o(out, 22, 4);
        gte_lwc2o(rec, 20, 0xC);
        gte_lwc2o(rec, 21, 0x10);
        gte_lwc2o(rec, 22, 0x14);
        gte_nop();
        gte_nop();
        gte_dpct_b();
        a = rec[8];
        words[9] = a;
        words[12] = (u_int)a >> 16;
        gte_swc2o(out, 20, 0x10);
        gte_swc2o(out, 21, 0x1C);
        gte_swc2o(out, 22, 0x28);
        words += 13;
        out += 13;
    }
    s->prim = out;
}

void emitLitPartTriangles(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    int normals;
    u_int w;
    int i0;
    int i1;
    int d;
    int op;
    u_long *link;
    int bias;

    xy = s->sxy;
    z = s->sz;
    out = s->prim;
    rec = s->list + 1;
    ot = s->nearOt;
    normals = s->normalsAddress;
    n = s->list[0];
    gte_mtc2(0x34808080, 6);
    words = (s32 *)out;
    for (i = 0; i < n; i++, rec += 6) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2_n(op, 24);
        if (op <= 0) {
            continue;
        }
        i0 = z[i0];
        i1 = z[i1];
        d = z[w];
        gte_mtc2(i0, 17);
        gte_mtc2(i1, 18);
        gte_mtc2(d, 19);
        gte_avsz3();
        gte_mfc2(d, 24);
        bias = s->bias;
        d >>= s->shift + 10;
        d -= bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        i0 = normals + ((u8 *)rec)[8] * 8;
        i1 = normals + ((u8 *)rec)[9] * 8;
        w = normals + ((u8 *)rec)[10] * 8;
        gte_ldv3(i0, i1, w);
        gte_nct();
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x09000000;
        *link = (u_long)out << 8 >> 8;
        i1 = rec[3];
        i0 = rec[4];
        d = rec[5];
        words[3] = i1;
        words[6] = i0;
        words[9] = d;
        gte_stsxy3_gt3(out);
        gte_strgb3_gt3(out);
        words += 10;
        out += 10;
    }
    s->prim = out;
}

void emitLitPartQuads(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    int normals;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int d;
    int op;
    u_long *link;
    int bias;
    int t;

    xy = s->sxy;
    z = s->sz;
    out = s->prim;
    rec = s->list + 1;
    ot = s->nearOt;
    normals = s->normalsAddress;
    n = s->list[0];
    gte_mtc2(0x3C808080, 6);
    words = (s32 *)out;
    for (i = 0; i < n; i++, rec += 6) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        d = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(d, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        d = (z[i0] + z[i1] + z[i2] + z[w]) >> 2;
        d >>= s->shift;
        bias = s->bias;
        d -= bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        i0 = normals + ((u8 *)rec)[8] * 8;
        gte_ldv0(i0);
        gte_ncs();
        i1 = normals + ((u8 *)rec)[9] * 8;
        i2 = normals + ((u8 *)rec)[10] * 8;
        w = normals + ((u8 *)rec)[11] * 8;
        gte_ldv2(w);
        gte_ldv1(i2);
        gte_swc2o(out, 22, 4);
        gte_ldv0(i1);
        gte_nct();
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        d = rec[3];
        words[2] = a;
        words[3] = d;
        t = rec[4];
        a = rec[5];
        words[9] = a;
        a = (u_int)a >> 16;
        words[6] = t;
        words[12] = a;
        gte_stsxy3_gt4q(out);
        gte_swc2o(out, 20, 0x10);
        gte_swc2o(out, 21, 0x1C);
        gte_swc2o(out, 22, 0x28);
        words += 13;
        out += 13;
    }
    s->prim = out;
}

/* The five-part renderer uses the lists following the model header. */
typedef struct {
    DrawModel model;
    s32 normals;
    s32 *triangles;
    s32 *quads;
} PartPrims;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PartPrims, normals) == 0x10 &&
               __builtin_offsetof(PartPrims, triangles) == 0x14 &&
               __builtin_offsetof(PartPrims, quads) == 0x18, "part lists");
_Static_assert(__builtin_offsetof(PartDraw, sxy) == 0x10 &&
               __builtin_offsetof(PartDraw, sz) == 0x2A4, "projection buffers");
#endif

void drawModelParts(DrawParts *entry, SceneDrawScratch *work)
{
#define draw ((PartDraw *)work)
    u_long *ot;
    u_long *link;
    s32 depth;
    s32 i;
    PartPrims *prims;
    s32 *src;
    s32 n;
    char *sxy;
    char *sz;
    s32 z;
    s32 t;
    s32 *v;
    s32 u;
    s32 packedZ;
    s32 r;
    s32 g;
    s32 b;
    s32 dp;

    for (; entry->lod >= 0; entry++) {
        ot = draw->prim;
        draw->prim = ot + 0x27;
        ClearOTagR(ot, 0x27);
        depth = entry->depth;
        draw->bias = depth;
        if (depth >= 0x1F && depth < 0x77F8) {
            depth >>= 3;
            link = &draw->ot[depth];
            addPrims(link, &ot[0x26], ot);
        }
        draw->shift = entry->lod;
        draw->nearOt = ot + 0x13;
        gte_SetRotMatrix(&entry->m);
        gte_SetTransMatrix(&entry->m);
        gte_SetLightMatrix(&entry->m2);
        if ((draw->filter = entry->filter) != 0 && entry->setup != 0) {
            entry->setup(draw);
        }
        for (i = 0; i < 5; i++) {
            /* The first triple advances both cursors to the start of the tables. */
            sxy = (char *)draw + 4;
            sz = (char *)draw + 0x29E;
            v = entry->vertices[i];
            prims = (PartPrims *)entry->models[i];
            src = v + 1;
            n = v[0];
            do {
                gte_lwc2o(src, 0, 0);
                gte_lwc2o(src, 2, 4);
                gte_lwc2o(src, 4, 8);
                packedZ = src[3];
                t = packedZ;
                gte_lwc2o(src, 5, 16);
                gte_mtc2(t, 1);
                t = packedZ >> 16;
                gte_mtc2(t, 3);
                gte_rtpt();
                src += 5;
                n -= 3;
                sxy += 12;
                sz += 6;
                gte_stsxy3c(sxy);
                gte_mfc2_n(z, 17);
                gte_sho(z, sz, 0);
                gte_mfc2_n(z, 18);
                gte_sho(z, sz, 2);
                gte_mfc2_n(z, 19);
                gte_sho(z, sz, 4);
            } while (n > 0);
            if (i != 0) {
                draw->normalsAddress = prims->normals;
                draw->list = prims->triangles;
                emitLitPartTriangles(draw);
                draw->list = prims->quads;
                emitLitPartQuads(draw);
            } else {
                gte_cfc2(r, 13);
                gte_cfc2(g, 14);
                gte_cfc2(b, 15);
                r >>= 2;
                g >>= 2;
                b >>= 2;
                gte_ctc2(r, 21);
                gte_ctc2(g, 22);
                gte_ctc2(b, 23);
                if (draw->filter != 0) {
                    dp = draw->filter->throttle;
                    if (dp < 0x800) {
                        dp = 0x1000 - (dp >> 2);
                    } else {
                        dp -= 0x800;
                        dp = 0xE00 - ((dp << 1) - (dp >> 2));
                    }
                    if (draw->sceneTicksLow & 1) {
                        u = dp + 8;
                        dp = u + (dp >> 5);
                    }
                } else {
                    dp = 0xE00;
                }
                gte_lddp(dp);
                draw->list = prims->triangles;
                emitDepthCuedPartTriangles(draw);
                draw->list = prims->quads;
                emitDepthCuedPartQuads(draw);
            }
        }
    }
#undef draw
}

void initAvionicsHudPackets(void)
{
    s32 buffer, i;
    POLY_F4 *quads;
    POLY_G3 *triangles;
    POLY_FT4 *textured;
    SPRT *sprites;
    POLY_FT3 *arrow;

    aviDisplay = allocResidentBytes(sizeof(AviDisplay));
    for (buffer = 0; buffer < 2; buffer++) {
        aviPackets = allocResidentBytes(sizeof(AviPackets));
        aviDisplay->buffers[buffer] = aviPackets;
        quads = aviPackets->quads;
        for (i = 0; i < 16; i++) {
            setPolyF4(quads);
            setSemiTrans(quads, 1);
            quads++;
        }
        triangles = aviPackets->triangles;
        for (i = 0; i < 4; i++) {
            setPolyG3(triangles);
            setSemiTrans(triangles, 1);
            triangles++;
        }
        textured = aviPackets->textured;
        for (i = 0; i < 12; i++) {
            setPolyFT4(textured);
            setSemiTrans(textured, 1);
            textured++;
        }
        for (i = 0; i < 64; i++) {
            setLineF2(&aviPackets->lines[i]);
            setSemiTrans(&aviPackets->lines[i], 1);
        }
        for (i = 0; i < 8; i++) {
            setLineG2(&aviPackets->gradients[i]);
            setSemiTrans(&aviPackets->gradients[i], 1);
        }
        for (i = 0; i < 1; i++) {
            setLineG4(&aviPackets->path[i]);
            setSemiTrans(&aviPackets->path[i], 1);
        }
        for (i = 0; i < 4; i++) {
            arrow = &aviPackets->arrows[i];
            setPolyFT3(arrow);
            arrow->r0 = 0x43;
            arrow->g0 = 0x13;
            arrow->b0 = 0;
            arrow->tpage = 0x36;
            arrow->clut = 0x7F98;
            arrow->u0 = 0x8A;
            arrow->v0 = 0x21;
            arrow->u1 = 0x9D;
            arrow->v1 = 0x21;
            arrow->u2 = 0x9D;
            arrow->v2 = 0x35;
            setSemiTrans(arrow, 1);
            if (i != 3)
                CatPrim(arrow, arrow + 1);
        }
        sprites = aviPackets->sprites;
        for (i = 0; i < 8; i++) {
            setSprt(sprites);
            setSemiTrans(sprites, 1);
            sprites->clut = 0x7F98;
            sprites++;
        }
        setSprt(&aviPackets->icon);
        aviPackets->icon.u0 = 0xEC;
        aviPackets->icon.v0 = 0x8C;
        aviPackets->icon.w = aviPackets->icon.h = 20;
        setSemiTrans(&aviPackets->icon, 1);
        SetDrawTPage(&aviPackets->page, 0, 1, 0x36);
    }
}

void drawAvionicsHud(Unk80063E4C *arg0)
{
    s32 h;
    s32 idx;

    beginAvionicsHudPackets();
    if (arg0->activeCamera->mode & 0x401) {
        drawOrientationMarkerForLookOffset(arg0, 0);
        drawHorizonLines(0);
        h = func_800A70E8();
        projectSight(arg0, 0);
        drawPitchLadder(arg0, 0);
        func_800A7138(0x78);
        drawCompassRing(arg0, 0);
        func_800A7138(h);
        drawSightCorners(arg0, 0);
    }
    if (stageScene->sceneState & 4) {
        idx = sharedHudState.targetSlot;
        drawTargetDirectionPointer(arg0, 0);
        if (idx != 0xFF) {
            if (~sceneObjectSlots[idx]->flags & 0x40) {
                drawPredictedAimPoint();
            }
        }
        if (sharedHudState.showBallisticImpact == 1) {
            drawBallisticImpactMarker(arg0);
        }
    }
    linkAvionicsHudPackets();
}

void beginAvionicsHudPackets(void)
{
    AviDisplay *p = aviDisplay;

    p->icon = 0;
    p->sprites = 0;
    p->path = 0;
    p->gradients = 0;
    p->lines = 0;
    p->textured = 0;
    p->triangles = 0;
    p->quads = 0;
    aviPackets = p->buffers[gameDisplayState->displayBufferIndex];
}


void linkAvionicsHudPackets(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    s32 i;

    if ((u32)aviDisplay->quads >= 16) {
        printf("AVIPKT %d\n", aviDisplay->quads);
    } else {
        for (i = 0; i < aviDisplay->quads; i++) {
            addPrim(ot, &aviPackets->quads[i]);
        }
    }
    for (i = 0; i < aviDisplay->triangles; i++) {
        addPrim(ot, &aviPackets->triangles[i]);
    }
    for (i = 0; i < aviDisplay->textured; i++) {
        addPrim(ot, &aviPackets->textured[i]);
    }
    for (i = 0; i < aviDisplay->lines; i++) {
        addPrim(ot, &aviPackets->lines[i]);
    }
    for (i = 0; i < aviDisplay->gradients; i++) {
        addPrim(ot, &aviPackets->gradients[i]);
    }
    for (i = 0; i < aviDisplay->path; i++) {
        addPrim(ot, &aviPackets->path[i]);
    }
    for (i = 0; i < aviDisplay->sprites; i++) {
        addPrim(ot, &aviPackets->sprites[i]);
    }
    if (aviDisplay->icon == 1) {
        addPrim(ot, &aviPackets->icon);
    }
    addPrim(ot, &aviPackets->page);
}

void drawOrientationMarkerForLookOffset(Unk80063E4C *arg0, s32 arg1)
{
    unsigned short *p = ((Unk80064400Arg *)arg0)->lookAngles;

    if ((unsigned short)(p[0] + 2) < 5 &&
        (unsigned short)(p[1] + 2) < 5 &&
        (unsigned short)(p[2] + 2) < 5)
        return;

    drawPlayerOrientationMarker(arg0, 0);
}

s32 projectSight(Unk80063E4C *ctx, int unused)
{
    MATRIX view;
    MATRIX offset;
    SVECTOR rot;
    SVECTOR point;
    DVECTOR screen;
    long depth, flag;
    LINE_F2 *line;
    int z;

    view.t[2] = 0;
    view.t[1] = 0;
    view.t[0] = 0;
    SetTransMatrix(&view);
    point.vx = 0;
    point.vy = 0;
    point.vz = 256;
    buildTransposedYxzRotationQ12(ctx->lookAngles, &view);
    SetRotMatrix(&view);
    z = RotTransPers(&point, (int *)&screen, &depth, &flag);
    sharedHudState.sightCenter = screen;
    sharedHudState.sightDepth = z;
    rot.vx = -ctx->sightOffset->vx;
    rot.vy = -ctx->sightOffset->vy;
    rot.vz = 0;
    if (rot.vx == 0 && rot.vy == 0)
        return 0;
    buildTransposedYxzRotationQ12(&rot, &offset);
    MulMatrix2(&offset, &view);
    SetRotMatrix(&view);
    if (RotTransPers(&point, (int *)&screen, &depth, &flag) > 0) {
        line = &aviPackets->lines[aviDisplay->lines];
        line->r0 = sharedHudState.brightRed;
        line->g0 = sharedHudState.brightGreen;
        line->b0 = sharedHudState.brightBlue;
        line->x0 = screen.vx - 2;
        line->x1 = screen.vx + 2;
        line->y0 = line->y1 = screen.vy;
        aviDisplay->lines++;
        line++;
        line->r0 = sharedHudState.brightRed;
        line->g0 = sharedHudState.brightGreen;
        line->b0 = sharedHudState.brightBlue;
        line->x0 = line->x1 = screen.vx;
        line->y0 = screen.vy - 3;
        line->y1 = screen.vy;
        aviDisplay->lines++;
    }
    return 0;
}

void drawPlayerOrientationMarker(Unk80063E4C *ctx, s32 unused)
{
    MATRIX m0;
    MATRIX m1;
    MATRIX m2;
    SVECTOR r;

    r.vx = stageScene->activeCamera->angleX;
    r.vy = stageScene->activeCamera->angleY;
    r.vz = stageScene->activeCamera->angleZ;
    buildTransposedYxzRotationQ12(&r, &m2);
    r.vx = sceneObjectSlots[0]->rotation.vx;
    r.vy = sceneObjectSlots[0]->rotation.vy;
    r.vz = sceneObjectSlots[0]->rotation.vz;
    buildYxzRotationQ12(&r, &m1);
    r.vy = 0;
    buildYxzRotationQ12(&r, &m0);
    m2.t[0] = 0;
    m0.t[0] = 0;
    m1.t[0] = 0;
    m2.t[1] = 0;
    m0.t[1] = 0;
    m1.t[1] = 0;
    m2.t[2] = 0x400;
    m0.t[2] = 0x400;
    m1.t[2] = 0x400;
    SetMulMatrix(&m2, &m1);
    SetTransMatrix(&m1);
    drawOrientationMarkerMesh(0xA0, 0xC8);
}

SVECTOR orientationMarkerCorners[4] = {
    {0, -20, 0, 0}, {0, 20, 180, 0}, {-90, 20, -30, 0}, {90, 20, -30, 0},
};

/* Compass labels in eighth-turn order. Single letters have no second glyph. */
u8 compassGlyphPairs[8][2] = {
    {0, 0xFF}, {0, 1}, {1, 0xFF}, {2, 1},
    {2, 0xFF}, {2, 3}, {3, 0xFF}, {0, 3},
};

void (*plainDrawSetup[6])(void *) = {
    0, drawMissileGlowQuad, drawMissileStarburst, drawThreeBladeRotor, drawFiveBladeRotor, drawTwinRotors,
};

void (*partDrawSetup[3])(void *) = {
    0, drawThrottleTrails, drawMaskedPartFan,
};

RECT stripSourceRect[1] = {{320, 256, 16, 64}};

/* Texture U and width for each compass glyph. */
u8 compassGlyphUv[4][2] = {
    {70, 15}, {86, 15}, {120, 16}, {104, 15},
};

void drawOrientationMarkerMesh(s32 x, s32 y)
{
    s32 xy[4];
    s32 pad[2]; /* FAKE(pad): eight unused bytes between the projected vertices and face tests */
    s32 face[4];
    long depth, flag;
    s32 i;
    s32 dim, bright;
    POLY_G3 *tri;
    LINE_G2 *edge;

    SetGeomOffset(x, y);
    for (i = 0; i < 4; i++)
        RotTransPers(&orientationMarkerCorners[i], &xy[i], &depth, &flag);
    SetGeomOffset(160, RENDER_CENTER_Y);
    face[0] = NormalClip(xy[0], xy[2], xy[1]);
    face[1] = NormalClip(xy[0], xy[1], xy[3]);
    face[2] = NormalClip(xy[0], xy[3], xy[2]);
    face[3] = NormalClip(xy[1], xy[2], xy[3]);
    dim = 0x10;
    bright = 0x40;
    tri = &aviPackets->triangles[aviDisplay->triangles];
    if (face[0] > 0) {
        tri->r0 = 0;
        tri->g0 = dim;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = dim;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = bright;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[0];
        *(s32 *)&tri->x1 = xy[2];
        *(s32 *)&tri->x2 = xy[1];
        tri++;
        aviDisplay->triangles++;
    }
    if (face[1] > 0) {
        tri->r0 = 0;
        tri->g0 = dim;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = bright;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = dim;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[0];
        *(s32 *)&tri->x1 = xy[1];
        *(s32 *)&tri->x2 = xy[3];
        tri++;
        aviDisplay->triangles++;
    }
    if (face[2] > 0) {
        tri->r0 = 0;
        tri->g0 = dim;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = dim;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = dim;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[0];
        *(s32 *)&tri->x1 = xy[3];
        *(s32 *)&tri->x2 = xy[2];
        tri++;
        aviDisplay->triangles++;
    }
    if (face[3] > 0) {
        tri->r0 = 0;
        tri->g0 = bright;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = dim;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = dim;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[1];
        *(s32 *)&tri->x1 = xy[2];
        *(s32 *)&tri->x2 = xy[3];
        aviDisplay->triangles++;
    }
    dim = 0x18;
    edge = &aviPackets->gradients[aviDisplay->gradients];
    if ((face[0] >= 0) || (face[1] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = bright;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[0];
        *(s32 *)&edge->x1 = xy[1];
        edge++;
        aviDisplay->gradients++;
    }
    if ((face[0] >= 0) || (face[2] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[0];
        *(s32 *)&edge->x1 = xy[2];
        edge++;
        aviDisplay->gradients++;
    }
    if ((face[1] >= 0) || (face[2] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[0];
        *(s32 *)&edge->x1 = xy[3];
        edge++;
        aviDisplay->gradients++;
    }
    if ((face[0] >= 0) || (face[3] >= 0)) {
        edge->r0 = 0;
        edge->g0 = bright;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[1];
        *(s32 *)&edge->x1 = xy[2];
        edge++;
        aviDisplay->gradients++;
    }
    if ((face[1] >= 0) || (face[3] >= 0)) {
        edge->r0 = 0;
        edge->g0 = bright;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[1];
        *(s32 *)&edge->x1 = xy[3];
        edge++;
        aviDisplay->gradients++;
    }
    if ((face[2] >= 0) || (face[3] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[2];
        *(s32 *)&edge->x1 = xy[3];
        aviDisplay->gradients++;
    }
}

void drawHorizonLines(s32 arg0)
{
    LINE_F2 *line = &aviPackets->lines[aviDisplay->lines];
    u8 r = sharedHudState.brightRed >> 1;
    u8 g = sharedHudState.brightGreen >> 1;
    u8 b = sharedHudState.brightBlue >> 1;

    line->r0 = r;
    line->g0 = g;
    line->b0 = b;
    line->x0 = 0;
    line->x1 = 60;
    line->y0 = line->y1 = RENDER_CENTER_Y;
    aviDisplay->lines++;
    line++;

    line->r0 = r;
    line->g0 = g;
    line->b0 = b;
    line->x0 = 260;
    line->x1 = 290;
    line->y0 = line->y1 = RENDER_CENTER_Y;
    aviDisplay->lines++;
    line++;

    line->r0 = r;
    line->g0 = g;
    line->b0 = b;
    line->x0 = 314;
    line->x1 = 320;
    line->y0 = line->y1 = RENDER_CENTER_Y;
    aviDisplay->lines++;
}

s32 drawPitchLadder(Unk80063E4C *ctx, s32 arg1)
{
    MATRIX rotation;
    DVECTOR left, right;
    MATRIX view;
    long depth, flag, first;
    s32 pitch;
    SVECTOR *v = (SVECTOR *)0x1F800000;
    SVECTOR *angles = v + 3;
    DVECTOR *label = (DVECTOR *)(v + 4);
    LINE_F2 *line;
    SPRT *digit;
    s32 i, fade, delta, degrees, value, y, z;
    u8 r, g, b;

    pitch = ctx->angles->vx;
    angles->vx = pitch;
    angles->vy = 0;
    angles->vz = ctx->angles->vz;
    buildTransposedYxzRotationQ12(angles, &rotation);
    buildTransposedYxzRotationQ12(ctx->lookAngles, &view);
    MulMatrix2(&view, &rotation);
    SetRotMatrix(&rotation);
    rotation.t[0] = rotation.t[1] = rotation.t[2] = 0;
    SetTransMatrix(&rotation);
    line = &aviPackets->lines[aviDisplay->lines];
    i = -4;
    angles->vx = (pitch / 227 + i) * 227;
    for (; i < 5; i++) {
        fade = (i < 0 ? 5 + i : 5 - i) * 2;
        fade = fade * fade * 4;
        if (fade > 255)
            fade = 255;
        r = sharedHudState.brightRed * fade >> 8;
        g = sharedHudState.brightGreen * fade >> 8;
        b = sharedHudState.brightBlue * fade >> 8;
        y = -angleSinTable[angles->vx & 0x3FFF] >> 4;
        v[0].vy = v[1].vy = v[2].vy = y;
        z = angleSinTable[(angles->vx & 0x3FFF) + 0x1000] >> 4;
        v[0].vz = v[1].vz = v[2].vz = z;
        if (!angles->vx) {
            delta = angles->vx - pitch;
            if (delta < 0)
                delta = -delta;
            if (delta < 445)
                delta = 445;
            v[0].vx = -100 - (delta >> 2);
            v[1].vx = -100 - (delta >> 1);
        } else {
            delta = angles->vx - pitch;
            if (delta < 0)
                delta = -delta;
            v[0].vx = -200 - (delta >> 4);
            v[1].vx = -200 - (delta >> 3);
        }
        v[2].vx = v[1].vx + 20;
        RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
        if (!(flag & 0x80000000)) {
            line->r0 = r;
            line->g0 = g;
            line->b0 = b;
            line++;
            aviDisplay->lines++;
        }
        v[0].vx = -v[0].vx;
        v[1].vx = -v[1].vx;
        v[2].vx = v[1].vx - 20;
        RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
        if (!(flag & 0x80000000)) {
            line->r0 = r;
            line->g0 = g;
            line->b0 = b;
            line++;
            aviDisplay->lines++;
        }
        angles->vx += 227;
    }

    angles->vx = pitch;
    v[0].vx = -208;
    v[1].vx = -192;
    v[2].vx = -152;
    v[0].vy = -angleSinTable[angles->vx & 0x3FFF] >> 4;
    v[0].vz = angleSinTable[(angles->vx & 0x3FFF) + 0x1000] >> 4;
    v[1].vy = v[0].vy;
    v[2].vy = v[0].vy;
    v[1].vz = v[0].vz;
    v[2].vz = v[0].vz;
    RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
    if (!(flag & 0x80000000)) {
        line->r0 = sharedHudState.brightRed;
        line->g0 = sharedHudState.brightGreen;
        line->b0 = sharedHudState.brightBlue;
        line++;
        aviDisplay->lines++;
    }
    first = flag;
    left = *label;
    v[0].vx = -v[0].vx;
    v[1].vx = -v[1].vx;
    v[2].vx = -v[2].vx;
    RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
    if (!(flag & 0x80000000)) {
        line->r0 = sharedHudState.brightRed;
        line->g0 = sharedHudState.brightGreen;
        line->b0 = sharedHudState.brightBlue;
        aviDisplay->lines++;
    }
    first |= flag;
    right = *label;
    if (!(first & 0x80000000)) {
        digit = &aviPackets->sprites[aviDisplay->sprites];
        degrees = pitch * 360 / 16384;
        if (degrees < 0) {
            setHudDigitSprite(-1, left.vx - 9, left.vy - 3, 3, digit++, sharedHudState.digitColor);
            aviDisplay->sprites++;
            setHudDigitSprite(-1, right.vx - 9, right.vy - 3, 3, digit++, sharedHudState.digitColor);
            aviDisplay->sprites++;
            degrees = -degrees;
        }
        value = (degrees / 10) % 10;
        setHudDigitSprite(value, left.vx - 4, left.vy - 3, 3, digit++, sharedHudState.digitColor);
        aviDisplay->sprites++;
        setHudDigitSprite(value, right.vx - 4, right.vy - 3, 3, digit++, sharedHudState.digitColor);
        aviDisplay->sprites++;
        value = degrees % 10;
        setHudDigitSprite(value, left.vx + 1, left.vy - 3, 3, digit++, sharedHudState.digitColor);
        aviDisplay->sprites++;
        setHudDigitSprite(value, right.vx + 1, right.vy - 3, 3, digit, sharedHudState.digitColor);
        aviDisplay->sprites++;
    }
    return 0;
}

s32 drawCompassLabel(Unk80063E4C *, s32);

s32 drawCompassRing(Unk80063E4C *ctx, s32 arg1)
{
    MATRIX m;
    long depth, flag;
    int angle;
    SVECTOR *v = (SVECTOR *)0x1F800000;
    DVECTOR *next = (DVECTOR *)0x1F800018;
    DVECTOR *prev = (DVECTOR *)0x1F800024;
    LINE_F2 *line;

    buildTransposedYxzRotationQ12((SVECTOR *)&stageScene->activeCamera->angleX, &m);
    SetRotMatrix(&m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetTransMatrix(&m);
    v->vy = ((angleSinTable[-ctx->angles->vx & 0x3FFF] >> 2) * 3) / 4;
    v->vx = 0;
    v->vz = 0x800;
    RotTransPers(v, (int *)prev, &depth, &flag);
    for (angle = 0x200; angle <= 0x4000; angle += 0x200) {
        v->vx = angleSinTable[angle & 0x3FFF] >> 3;
        v->vz = angleSinTable[(angle & 0x3FFF) + 0x1000] >> 3;
        RotTransPers(v, (int *)next, &depth, &flag);
        if (flag < 0) {
            *prev = *next;
        } else {
            line = &aviPackets->lines[aviDisplay->lines];
            line->r0 = sharedHudState.brightRed;
            line->g0 = sharedHudState.brightGreen;
            line->b0 = sharedHudState.brightBlue;
            *(s32 *)&line->x0 = *(s32 *)prev;
            *(s32 *)&line->x1 = *(s32 *)next;
            aviDisplay->lines++;
            *prev = *next;
            drawCompassLabel(ctx, angle);
        }
    }
    return 0;
}

#define COMPASS_QUAD(a, b, c, d, letter) { \
    poly->tpage = 0x36; \
    poly->clut = 0x7F98; \
    poly->r0 = sharedHudState.dimRed >> 2; \
    poly->g0 = sharedHudState.dimGreen >> 2; \
    poly->b0 = sharedHudState.dimBlue >> 2; \
    *(s32 *)&poly->x0 = xy[a]; \
    *(s32 *)&poly->x1 = xy[b]; \
    *(s32 *)&poly->x2 = xy[c]; \
    *(s32 *)&poly->x3 = xy[d]; \
    { \
        u8 *uv = compassGlyphUv[compassGlyphPairs[dir][letter]]; \
        poly->u0 = uv[0]; \
        poly->v0 = 40; \
        poly->u1 = uv[0] + uv[1]; \
        poly->v1 = 40; \
        poly->u2 = uv[0]; \
        poly->v2 = 50; \
        poly->u3 = uv[0] + uv[1]; \
        poly->v3 = 50; \
    } \
}

s32 drawCompassLabel(Unk80063E4C *ctx, s32 angle)
{
    SVECTOR v[6];
    s32 xy[6];
    long depth, flag;
    s32 dir, y, top;
    s32 x0, x1, x2, z0, z1, z2;
    POLY_FT4 *poly;

    angle &= 0x3FFF;
    if (angle & 0x7FF)
        return -1;

    dir = angle >> 11;
    if (angle & 0x800) {
        x0 = angleSinTable[(angle - 192) & 0x3FFF] >> 3;
        x1 = angleSinTable[angle & 0x3FFF] >> 3;
        z0 = angleSinTable[((angle - 192) & 0x3FFF) + 0x1000] >> 3;
        x2 = angleSinTable[(angle + 192) & 0x3FFF] >> 3;
        y = ((angleSinTable[-ctx->angles->vx & 0x3FFF] >> 2) * 3) >> 2;
        z1 = angleSinTable[(angle & 0x3FFF) + 0x1000] >> 3;
        z2 = angleSinTable[((angle + 192) & 0x3FFF) + 0x1000] >> 3;
        top = y - 144;

        v[0].vx = x0;
        v[0].vz = z0;
        v[1].vx = x1;
        v[1].vz = z1;
        v[2].vx = x2;
        v[2].vz = z2;
        v[3].vx = x0;
        v[3].vz = z0;
        v[4].vx = x1;
        v[4].vz = z1;
        v[5].vx = x2;
        v[5].vz = z2;
        v[3].vy = y;
        v[4].vy = y;
        v[5].vy = y;
        v[0].vy = top;
        v[1].vy = top;
        v[2].vy = top;

        RotTransPers3(v, v + 1, v + 2, xy, xy + 1, xy + 2, &depth, &flag);
        RotTransPers3(v + 3, v + 4, v + 5, xy + 3, xy + 4, xy + 5, &depth, &flag);

        poly = &aviPackets->textured[aviDisplay->textured];
        COMPASS_QUAD(0, 1, 3, 4, 0);
        poly++;
        aviDisplay->textured++;
        COMPASS_QUAD(1, 2, 4, 5, 1);
    } else {
        x0 = angleSinTable[(angle - 128) & 0x3FFF] >> 3;
        x1 = angleSinTable[(angle + 128) & 0x3FFF] >> 3;
        z0 = angleSinTable[((angle - 128) & 0x3FFF) + 0x1000] >> 3;
        y = ((angleSinTable[-ctx->angles->vx & 0x3FFF] >> 2) * 3) >> 2;
        top = y - 196;
        z1 = angleSinTable[((angle + 128) & 0x3FFF) + 0x1000] >> 3;
        v[0].vx = x0;
        v[0].vz = z0;
        v[1].vx = x1;
        v[1].vz = z1;
        v[2].vx = x0;
        v[2].vz = z0;
        v[3].vx = x1;
        v[3].vz = z1;
        v[2].vy = y;
        v[3].vy = y;
        v[0].vy = top;
        v[1].vy = top;

        RotTransPers3(v, v + 1, v + 2, xy, xy + 1, xy + 2, &depth, &flag);
        RotTransPers(v + 3, xy + 3, &depth, &flag);

        poly = &aviPackets->textured[aviDisplay->textured];
        COMPASS_QUAD(0, 1, 2, 3, 0);
    }
    return ++aviDisplay->textured;
}

#undef COMPASS_QUAD


s32 drawTargetDirectionPointer(Unk80063E4C *arg0, s32 arg1)
{
    union {
        struct { DVECTOR pad[2]; VECTOR local; } view;
        DVECTOR xy[3];
    } scratch;
    ObjectSlotState *target;
    TargetMarkerSlot *screen;
    LINE_G4 *line;
    s32 angle, elevation, i;
    s32 dx, dy;
    s16 height;
    s32 width;
    s32 sine, cosine;
    u8 r, g, b;

    if (sharedHudState.targetSlot == 0xFF)
        return 0;
    target = objectSlotState[sharedHudState.targetSlot];
    if (!target)
        return 0;
    if (!(target->trackingFlags & 1))
        return 0;
    if (target->angleFromForward < 0x400 && (~target->projectionFlags & 0x20000))
        return 0;
    if (target->projectionFlags & 0x20000) {
        screen = targetMarkerSlots[sharedHudState.targetSlot];
        if (!screen)
            return 0;
        dx = screen->projectedX - 160;
        dy = screen->projectedY - RENDER_CENTER_Y;
        if (SquareRoot0(dx * dx + dy * dy) < 64)
            return 0;
    }
    getLocalPositionDelta(&stageScene->activeCamera->positionX, &sceneObjectSlots[sharedHudState.targetSlot]->position, &scratch.view.local);
    angle = angleAtan2(scratch.view.local.vx, scratch.view.local.vy);
    elevation = angleAtan2(SquareRoot0(scratch.view.local.vx * scratch.view.local.vx +
                                        scratch.view.local.vy * scratch.view.local.vy),
                              scratch.view.local.vz);
    height = angleSinTable[(elevation >> 1) & 0x3FFF] >> 9;
    scratch.xy[0].vx = 0;
    width = height;
    scratch.xy[0].vy = width;
    if (width < 6)
        scratch.xy[0].vy = 6;
    width = 11 - (height >> 1);
    if (width < 3)
        width = 3;
    scratch.xy[1].vx = width;
    scratch.xy[2].vx = -width;
    scratch.xy[1].vy = 0;
    scratch.xy[2].vy = 0;
    sine = angleSinTable[angle & 0x3FFF];
    cosine = angleSinTable[(angle & 0x3FFF) + 0x1000];
    dx = ((sine * 3) >> 10) + 160;
    dy = ((cosine * 3) >> 10) + RENDER_CENTER_Y;
    for (i = 0; i < 3; i++) {
        s16 x = scratch.xy[i].vx;
        s16 y = scratch.xy[i].vy;
        scratch.xy[i].vx = ((cosine * x + sine * y) >> 14) + dx;
        scratch.xy[i].vy = ((-sine * x + cosine * y) >> 14) + dy;
    }
    r = sharedHudState.brightRed >> 2;
    g = sharedHudState.brightGreen >> 2;
    b = sharedHudState.brightBlue >> 2;
    line = &aviPackets->path[aviDisplay->path];
    line->r0 = r;
    line->g0 = g;
    line->b0 = b;
    line->r1 = sharedHudState.brightRed;
    line->g1 = sharedHudState.brightGreen;
    line->b1 = sharedHudState.brightBlue;
    line->r2 = r;
    line->g2 = g;
    line->b2 = b;
    line->r3 = r;
    line->g3 = g;
    line->b3 = b;
    *(s32 *)&line->x0 = *(s32 *)&scratch.xy[1];
    *(s32 *)&line->x1 = *(s32 *)&scratch.xy[0];
    *(s32 *)&line->x2 = *(s32 *)&scratch.xy[2];
    *(s32 *)&line->x3 = *(s32 *)&scratch.xy[1];
    aviDisplay->path++;
    return 0;
}

void drawSightCorners(Unk80063E4C *ctx, s32 unused)
{
    AviPackets *base;
    int angle, radius, offset, x, y;
    POLY_FT3 *q;
    SharedHudState *p = &sharedHudState;

    if (p->sightDepth > 0) {
        radius = func_800A70E8();
        angle = ctx->targetHalfAngle & 0x3FFF;
        radius = (radius * angleSinTable[angle]) / angleSinTable[angle + 0x1000];
        base = aviPackets;
        offset = (radius * 3) >> 2;
        x = p->sightCenter.vx - offset;
        y = p->sightCenter.vy - offset;
        q = &base->arrows[0];
        q->y0 = y;
        q->y1 = y;
        q->x0 = x + 0x13;
        q->x1 = x;
        q->x2 = x;
        q->y2 = y + 0x14;
        x = p->sightCenter.vx + offset;
        q = &base->arrows[1];
        q->y0 = y;
        q->y1 = y;
        q->y2 = y + 0x14;
        q->x0 = x - 0x13;
        q->x1 = x;
        q->x2 = x;
        x = p->sightCenter.vx - offset;
        y = p->sightCenter.vy + offset;
        q = &base->arrows[2];
        q->x0 = x + 0x13;
        q->y0 = y;
        q->x1 = x;
        q->y1 = y;
        q->x2 = x;
        q->y2 = y - 0x14;
        x = p->sightCenter.vx + offset;
        q = &base->arrows[3];
        q->y0 = y;
        q->y1 = y;
        q->x0 = x - 0x13;
        q->x1 = x;
        q->x2 = x;
        q->y2 = y - 0x14;
        addPrims(stageScene->activeOrderingTable, &base->arrows[0], &base->arrows[3]);
    }
}

extern VECTOR predictedPositions[32];

int drawPredictedAimPoint(void)
{
    MATRIX m;
    VECTOR ahead;
    VECTOR out;
    SVECTOR sv;
    int sxy[2];
    long p;
    long flag;
    Unk800BCE4C *obj;
    ObjectSlotState *target;
    VECTOR *pt;
    VECTOR *points;
    VECTOR *shown;
    SPRT *icon;
    s32 back;
    s32 row;
    s32 newest;

    obj = sceneObjectSlots[0];
    buildYxzRotationQ12(&obj->rotation, &m);
    SetRotMatrix(&m);
    ahead.vx = 0;
    ahead.vy = 0;
    ahead.vz = 0x1580000;
    ApplyRotMatrixLV(&ahead, &out);
    if (~gameDisplayState->flags & 0x20000000) {
        savedPointIndices[0]++;
    }
    if (savedPointIndices[0] >= 32) {
        savedPointIndices[0] = 0;
    }
    points = predictedPositions;
    newest = savedPointIndices[0];
    pt = points + newest;
    pt->vx = obj->position.vx + out.vx + (obj->velocity.vx << 5);
    pt->vy = obj->position.vy + out.vy + (obj->velocity.vy << 5);
    pt->vz = obj->position.vz + out.vz + (obj->velocity.vz << 5);
    target = objectSlotState[sharedHudState.targetSlot];
    if (target == 0) {
        return 1;
    }
    back = (target->playerDistance << 5) / objectViewState.closeTargetRange;
    if (back >= 32) {
        back = 31;
    }
    row = back >> 1;
    row = (row & 3) + (row & 12) * 16;
    {
        Unk800BCE54_28 *view = stageScene->activeCamera;

        savedPointIndices[1] = (newest - back) & 31;
        buildTransposedYxzRotationQ12((SVECTOR *)((char *)view + 0x14), &m);
    }
    m.t[0] = m.t[1] = m.t[2] = 0;
    shown = points + savedPointIndices[1];
    sv.vx = (shown->vx - stageScene->activeCamera->positionX) >> 12;
    sv.vy = (shown->vy - stageScene->activeCamera->positionY) >> 12;
    sv.vz = (shown->vz - stageScene->activeCamera->positionZ) >> 12;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    RotTransPers(&sv, sxy, &p, &flag);
    if (flag < 0) {
        return 0;
    }
    if (target->trackingFlags & 0x20) {
        icon = &aviPackets->icon;
        icon->r0 = sharedHudState.dimRed;
        icon->g0 = sharedHudState.dimGreen;
        icon->b0 = sharedHudState.dimBlue;
        icon->clut = row + 0x7E18;
        icon->x0 = ((DVECTOR *)sxy)->vx - 10;
        icon->y0 = ((DVECTOR *)sxy)->vy - 10;
        aviDisplay->icon++;
    }
}

s32 countBallisticFallFrames(s32, s32);

#ifdef REGION_INTERNATIONAL
/* Scene setup maps the selected slot to this byte before rendering. */
extern u8 activeMissionId;
#endif

void drawBallisticImpactMarker(Unk80063E4C *ctx)
{
    SVECTOR point;
    SVECTOR screen;
    MATRIX matrix;
    VECTOR offset;
    long depth, flag;
    Unk800BCE4C *player = sceneObjectSlots[0];
    LINE_F2 *line;
    VECTOR *camera;
    s32 idx = sharedHudState.targetSlot;
    s32 height, delta, frames;

#ifdef REGION_INTERNATIONAL
    if (idx != 0xFF && (activeMissionId == 13 || (~objectSlotFlags[idx] & 0x400)))
#else
    if (idx != 0xFF && (gameDisplayState->missionSlot == 13 || (~objectSlotFlags[idx] & 0x400)))
#endif
    {
        height = sceneObjectSlots[idx]->position.vy;
        if (height < player->position.vy)
            height = ctx->groundY;
    } else {
        height = ctx->groundY;
    }
    delta = 0;
    if (player->position.vy < height)
        delta = height - player->position.vy;
    frames = countBallisticFallFrames(delta, player->velocity.vy + (player->velocity.vy >> 1));
    if (gameDisplayState->primaryWeaponId == 9 || (shouldUseAlternateWeapon() == 1 && gameDisplayState->alternateWeaponId == 9)) {
        offset.vx = player->velocity.vx * frames;
        offset.vz = player->velocity.vz * frames;
    } else {
        offset.vx = (player->velocity.vx + (player->velocity.vx >> 1)) * frames;
        offset.vz = (player->velocity.vz + (player->velocity.vz >> 1)) * frames;
    }
    camera = (VECTOR *)&stageScene->activeCamera->positionX;
    point.vx = (player->position.vx + offset.vx - camera->vx) >> 12;
    point.vy = (height - camera->vy) >> 12;
    point.vz = (player->position.vz + offset.vz - camera->vz) >> 12;
    buildTransposedYxzRotationQ12((SVECTOR *)&stageScene->activeCamera->angleX, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransPers(&point, (s32 *)&screen, &depth, &flag);
    line = &aviPackets->lines[aviDisplay->lines];
    line->r0 = sharedHudState.brightRed;
    line->g0 = sharedHudState.brightGreen;
    line->b0 = sharedHudState.brightBlue;
    line->x0 = screen.vx - 10;
    line->y0 = screen.vy - 10;
    line->x1 = screen.vx + 10;
    line->y1 = screen.vy + 10;
    aviDisplay->lines++;
    line++;
    line->r0 = sharedHudState.brightRed;
    line->g0 = sharedHudState.brightGreen;
    line->b0 = sharedHudState.brightBlue;
    line->x0 = screen.vx - 10;
    line->y0 = screen.vy + 10;
    line->x1 = screen.vx + 10;
    line->y1 = screen.vy - 10;
    aviDisplay->lines++;
    line++;
    line->r0 = sharedHudState.brightRed;
    line->g0 = sharedHudState.brightGreen;
    line->b0 = sharedHudState.brightBlue;
    line->x0 = screen.vx;
    line->y0 = screen.vy - 6;
    line->x1 = screen.vx + 6;
    line->y1 = screen.vy;
    aviDisplay->lines++;
    line++;
    line->r0 = sharedHudState.brightRed;
    line->g0 = sharedHudState.brightGreen;
    line->b0 = sharedHudState.brightBlue;
    line->x0 = screen.vx + 6;
    line->y0 = screen.vy;
    line->x1 = screen.vx;
    line->y1 = screen.vy + 6;
    aviDisplay->lines++;
    line++;
    line->r0 = sharedHudState.brightRed;
    line->g0 = sharedHudState.brightGreen;
    line->b0 = sharedHudState.brightBlue;
    line->x0 = screen.vx;
    line->y0 = screen.vy + 6;
    line->x1 = screen.vx - 6;
    line->y1 = screen.vy;
    aviDisplay->lines++;
    line++;
    line->r0 = sharedHudState.brightRed;
    line->g0 = sharedHudState.brightGreen;
    line->b0 = sharedHudState.brightBlue;
    line->x0 = screen.vx - 6;
    line->y0 = screen.vy;
    line->x1 = screen.vx;
    line->y1 = screen.vy - 6;
    aviDisplay->lines++;
}

int countBallisticFallFrames(int a0, int a1)
{
    int sum;
    int i;

    sum = 0;
    i = 0;
    if (a0 > 0)
    {
        do
        {
            a1 += 0x29D;
            sum += a1;
            i++;
        } while (sum < a0);
    }
    return i;
}

/* Blends two vertex lists (a count, then five-word records of three packed
   positions as projectTerrainPointTriples reads them) by arg0 into a third: each vertex of
   the first goes to IR1-3, the matching one of the second to the far colour,
   and INTPL gives the result. Returns the end of the output. The second
   parameter's register then holds the first list's packed depth word. */
u_long *blendPackedVertexLists(s32 arg0, s32 *arg1, s32 *arg2, u_long *arg3)
{
    s32 *a;
    s32 *b;
    s16 *o;
    s32 n;
    s32 ax;
    s32 ay;
    s32 az;
    s32 bx;
    s32 by;
    s32 bz;
    s32 wb;

    gte_mtc2(arg0, 8);
    a = arg1 + 1;
    b = arg2 + 1;
    o = (s16 *)arg3 - 8;
    n = arg1[0];
    arg3[0] = n;
    do {
        ax = a[0];
        az = *(s16 *)&a[3];
        arg1 = (s32 *)a[3];
        ay = ax >> 16;
        ax = (s16)ax;
        gte_mtc2(ax, 9);
        gte_mtc2(ay, 10);
        gte_mtc2(az, 11);
        bx = b[0];
        bz = *(s16 *)&b[3];
        by = bx >> 16;
        bx = (s16)bx;
        wb = b[3];
        gte_ctc2(bx, 21);
        gte_ctc2(by, 22);
        gte_ctc2(bz, 23);
        gte_intpl();
        o += 10;
        bx = b[1];
        bz = wb >> 16;
        by = bx >> 16;
        bx = (s16)bx;
        gte_mfc2(ax, 9);
        gte_mfc2(ay, 10);
        gte_mfc2(az, 11);
        o[0] = ax;
        o[1] = ay;
        o[6] = az;
        ax = a[1];
        az = (s32)arg1 >> 16;
        ay = ax >> 16;
        ax = (s16)ax;
        gte_mtc2(ax, 9);
        gte_mtc2(ay, 10);
        gte_mtc2(az, 11);
        gte_ctc2(bx, 21);
        gte_ctc2(by, 22);
        gte_ctc2(bz, 23);
        gte_intpl();
        bx = b[2];
        bz = *(s16 *)&b[4];
        by = bx >> 16;
        bx = (s16)bx;
        gte_mfc2(ax, 9);
        gte_mfc2(ay, 10);
        gte_mfc2(az, 11);
        o[2] = ax;
        o[3] = ay;
        o[7] = az;
        ax = a[2];
        az = *(s16 *)&a[4];
        ay = ax >> 16;
        ax = (s16)ax;
        gte_mtc2(ax, 9);
        gte_mtc2(ay, 10);
        gte_mtc2(az, 11);
        gte_ctc2(bx, 21);
        gte_ctc2(by, 22);
        gte_ctc2(bz, 23);
        gte_intpl();
        a += 5;
        b += 5;
        n -= 3;
        gte_mfc2(ax, 9);
        gte_mfc2(ay, 10);
        gte_mfc2(az, 11);
        o[4] = ax;
        o[5] = ay;
        o[8] = az;
    } while (n > 0);
    o += 10;
    return (u_long *)o;
}

u_long *blendVertexPairWithBase(s32 frac, s32 weight, s32 *base, s32 *a, s32 *b,
                      u_long *out, u_long *scratch)
{
    blendPackedVertexLists(frac, a, b, scratch);
    return blendPackedVertexLists(weight, base, (s32 *)scratch, out);
}

void resolveFarModelFrames(DrawFar *arg0, SceneDrawScratch *arg1)
{
    s32 lod;
    s32 frac;
    s32 next;
    s32 *m0;
    s32 *m1;
    s32 *dst;

    for (; arg0->model != 0; arg0++) {
        if (~arg0->modelFlags & 4) {
            continue;
        }
        lod = (s16)arg0->modelFrameQ12 >> 12;
        frac = arg0->modelFrameQ12 & 0xFFF;
        if (lod < 0) {
            lod = 0;
        }
        if (lod > 4) {
            lod = 4;
        }
        if (frac != 0) {
            next = 4;
            if (lod < 4) {
                next = lod + 1;
            }
            m0 = (s32 *)arg0->slot[lod];
            m1 = (s32 *)arg0->slot[next];
            dst = (s32 *)arg1->outputCursor;
            arg1->outputCursor = (u_long *)(dst + 9);
            copyWordsForward(dst, m0, 9);
            dst[1] = (s32)arg1->outputCursor;
            arg1->outputCursor = blendPackedVertexLists(frac, (s32 *)m0[1], (s32 *)m1[1], arg1->outputCursor);
            arg0->model = (DrawModel *)dst;
        } else {
            arg0->model = arg0->slot[lod];
        }
    }
}

void resolvePlainModelFrames(DrawPlain *arg0, SceneDrawScratch *arg1)
{
    s32 lod;
    s32 frac;
    s32 next;
    DrawModel *m0;
    DrawModel *m1;
    s32 *v0;
    s32 *v1;

    for (; arg0->lod >= 0; arg0++) {
        if (~arg0->modelFlags & 4) {
            continue;
        }
        lod = arg0->modelFrameQ12 >> 12;
        frac = arg0->modelFrameQ12 & 0xFFF;
        if (lod < 0) {
            lod = 0;
        }
        if (lod > 4) {
            lod = 4;
        }
        m0 = arg0->slot[lod * 4];
        arg0->model = m0;
        if (frac == 0) {
            continue;
        }
        next = 4;
        if (lod < 4) {
            next = lod + 1;
        }
        m1 = arg0->slot[next * 4];
        if (arg0->lod == 0) {
            v0 = m0->mesh[0];
            v1 = m1->mesh[0];
        } else if (arg0->lod == 1) {
            v0 = m0->mesh[1];
            v1 = m1->mesh[1];
        } else {
            v0 = m0->mesh[2];
            v1 = m1->mesh[2];
        }
        arg0->mesh = arg1->outputCursor;
        arg1->outputCursor = blendPackedVertexLists(frac, v0, v1, arg1->outputCursor);
    }
}

u_long *blendTwoAxisPartVertices(s32 arg0, s32 arg1, void **arg2, u_long *out, u_long *scratch)
{
    s32 *base = arg2[0];
    s32 *a;
    s32 *b;
    s32 t;
    s32 len;

    if (arg0 < 0) {
        a = arg2[2];
        arg0 = -arg0;
    } else {
        a = arg2[1];
    }
    if (arg1 < 0) {
        b = arg2[4];
        arg1 = -arg1;
    } else {
        b = arg2[3];
    }
    if (arg0 == arg1) {
        t = 0x800;
    } else if (arg1 < arg0) {
        t = (arg1 << 11) / arg0;
    } else {
        t = 0x1000 - (arg0 << 11) / arg1;
    }
    arg0 += arg1;
    if (t < 0x800) {
        len = (arg0 * (0x1000 - t)) >> 12;
    } else {
        len = (arg0 * t) >> 12;
    }
    if (len > 0x1000) {
        len = 0x1000;
    }
    return blendVertexPairWithBase(t, len, base, a, b, out, scratch);
}

u_long *blendBrakePartVertices(s32 arg0, void **parts, u_long *out)
{
    return blendPackedVertexLists(arg0, parts[0], parts[1], out);
}

u_long *blendYAxisPartVertices(s32 arg0, void **parts, u_long *out)
{
    s32 *b;

    if (arg0 < 0) {
        arg0 = -arg0;
        b = parts[2];
    } else {
        b = parts[1];
    }
    return blendPackedVertexLists(arg0, parts[0], b, out);
}

void blendFilteredPartVertices(DrawParts *part, SceneDrawScratch *work)
{
    AxisFilter *p;
    u_long *cursor;

    while (part->lod >= 0) {
        p = part->filter;
        part->vertices[2] = work->outputCursor;
        cursor = blendTwoAxisPartVertices(p->z, p->x, part->blendSources, work->outputCursor, (u_long *)&work->blendScratchStart);
        work->outputCursor = cursor;
        part->vertices[3] = cursor;
        cursor = blendBrakePartVertices(p->brake, &part->blendSources[5], work->outputCursor);
        work->outputCursor = cursor;
        part->vertices[4] = cursor;
        work->outputCursor = blendYAxisPartVertices(p->y, &part->blendSources[7], work->outputCursor);
        part++;
    }
}

Unk80067380 *collectSceneObjectsAndEffects(Unk80067380 *out)
{
    int i, type;
    int skip;
    int selected;
    u32 mask;
    Unk800BCE4C *p;
    Unk800BD080_C8 *e;

    skip = stageScene->activeCamera->fC4;
    selected = stageScene->activeCamera->fC8;
    for (i = 0; i < 0x20; i++) {
        p = sceneObjectSlots[i];
        if ((p->flags & 0x14000) != 0x14000) continue;
        if (skip == i) continue;
        if (p->modelFlags & 1) {
            if (selected == i && (stageScene->activeCamera->mode & 6)) {
                out->drawListMask = 2;
            } else {
                out->drawListMask = 4;
            }
        } else {
            out->drawListMask = 1;
        }
        out->modelIndex = p->modelIndex;
        out->modelFlags = p->modelFlags;
        out->modelFrameQ12 = p->modelFrameQ12;
        out->pose = &p->position;
        out->objectFlags = p->flags;
        out->plainSetupIndex = 0;
        out->partSetupIndex = 0;
        type = p->objectTypeId;
        if (type == PLAIN_SETUP_3_ID) {
            out->plainSetupIndex = 3;
        } else if (type == PLAIN_SETUP_4_ID) {
            out->plainSetupIndex = 4;
        } else if (type == PLAIN_SETUP_5_ID) {
            out->plainSetupIndex = 5;
        }
        if (type == PART_SETUP_2_ID) {
            out->partSetupIndex = 2;
        } else {
            out->partSetupIndex = 1;
        }
        if (selected == i) {
            out->cameraSelected = 1;
        } else {
            out->cameraSelected = 0;
        }
        out++;
    }
    mask = particlePools->weaponProjectileMask;
    if (mask) {
        for (i = 0; i < 0x20; i++) {
            if (!(~mask & (1U << i))) {
                e = &particlePools->weaponProjectiles[i];
                out->drawListMask = 1;
                if (e->modelSelector) {
                    out->modelIndex = e->modelSelector + 0x17;
                    out->modelFlags = 0;
                    out->pose = &e->positionX;
                    out->objectFlags = 0;
                    out->cameraSelected = 0;
                    out->plainSetupIndex = 0;
                    out->partSetupIndex = 0;
                    if (e->renderFlags & 0x10) out->plainSetupIndex = 1;
                    if (e->renderFlags & 0x20) out->plainSetupIndex = 2;
                    out++;
                }
            }
        }
    }
    out->modelIndex = 0xFF;
    return out;
}

Unk80067380 *appendExtendedSceneObjects(Unk80067380 *arg0)
{
    s32 i;
    s32 skip = stageScene->activeCamera->fC4 - 0x20;
    s32 sel = stageScene->activeCamera->fC8;

    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *obj = extendedSceneObjects[i];

        if ((obj->flags & 0x14000) == 0x14000 && skip != i) {
            if (obj->modelFlags & 2) {
                arg0->drawListMask = 8;
            } else {
                arg0->drawListMask = 0x10;
            }
            arg0->modelIndex = obj->modelIndex;
            arg0->modelFlags = obj->modelFlags;
            arg0->modelFrameQ12 = obj->modelFrameQ12;
            arg0->pose = &obj->position;
            arg0->objectFlags = obj->flags;
            arg0->plainSetupIndex = 0;
            arg0->partSetupIndex = 0;
            if (obj->objectTypeId == PLAIN_SETUP_3_ID) {
                arg0->plainSetupIndex = 3;
            } else if (obj->objectTypeId == PLAIN_SETUP_4_ID) {
                arg0->plainSetupIndex = 4;
            } else if (obj->objectTypeId == PLAIN_SETUP_5_ID) {
                arg0->plainSetupIndex = 5;
            }
            if (sel == i) {
                arg0->cameraSelected = 1;
            } else {
                arg0->cameraSelected = 0;
            }
            arg0++;
        }
    }
    arg0->modelIndex = 0xFF;
    return arg0;
}

/* Sorts the frame's object list (16-byte entries ended by a 0xFF model) into
   four draw lists and a list of screen marks. An entry further than 0x22018
   taxicab units (in 1/1024ths) from the eye is dropped. One with no flag in
   0xF is a far object: one fixed model, position only. The others pick one
   of three models by distance and one of three meshes of it (lod 0 to 2),
   then go to the plain list (flags 9), the list with animated parts (flag 2,
   which also gets the control filter and a second matrix) or the list of
   parts without animation. Each is culled against the view by its radius
   projected at its depth. Every list ends with a marker.
   cam->f20, f22 and the filter axes are read as unsigned and cast back. */
#define TB ((DrawTables *)arg0)
#define O1 ((DrawPlain *)arg2)
#define O2 ((DrawParts *)arg3)
#define O3 ((DrawParts *)arg4)
#define O4 ((DrawFar *)arg5)
#define MK ((DrawMarks *)arg6)

void buildSceneDrawLists(s32 arg0, Unk80067380 *arg1, void *arg2, void *arg3, void *arg4, void *arg5, s32 *arg6)
{
    MATRIX m;
    SVECTOR ang;
    Unk800BCE54_28 *cam;
    VECTOR *eye;
    MATRIX *rot;
    MATRIX *rot2;
    int lim;
    int h;
    int halfw;
    int halfh;
    AxisFilter *filter;
    int lod;
    int x, y, z;
    int idx;

    cam = stageScene->activeCamera;
    h = cam->projectionScale;
    lim = h << 2;
    lim += h << 3;
    eye = (VECTOR *)&cam->positionX;
    rot = &stageScene->viewMatrix;
    rot2 = &stageScene->lightMatrix;
    halfw = (s16)*(u16 *)&cam->screenWidth >> 1;
    halfh = (s16)*(u16 *)&cam->screenHeight >> 1;
    for (; arg1->modelIndex != 0xFF; arg1++) {
        VECTOR *pos = arg1->pose;
        int dx = pos->vx - eye->vx;
        int dy = pos->vy - eye->vy;
        int dz = pos->vz - eye->vz;
        int dist;

        x = dx >> 10;
        y = dy >> 10;
        z = dz >> 10;
        dist = abs(x) + abs(y) + abs(z);
        if (dist > 0x22018) {
            continue;
        }
        if (arg1->drawListMask & 0xF) {
            DrawModel *model;
            void *mesh;

            idx = arg1->modelIndex;
            idx *= 4;
            filter = flightAxisFilter;
            if (lim * 4 < dist) {
                idx += 2;
            } else if (lim * 2 < dist) {
                idx += 1;
            }
            model = TB->near[idx];
            if (lim < dist) {
                lod = 0;
                mesh = model->mesh[0];
            } else if ((lim >> 1) < dist) {
                lod = 1;
                mesh = model->mesh[1];
            } else {
                lod = 2;
                mesh = model->mesh[2];
            }
            x >>= 2 - lod;
            y >>= 2 - lod;
            z >>= 2 - lod;
            gte_SetRotMatrix(rot);
            gte_mtc2_2((x & 0xFFFF) | (y << 16), z, 0, 1);
            gte_rtps();
            if (arg1->drawListMask & 9) {
                O1->modelFlags = arg1->modelFlags;
                O1->modelFrameQ12 = arg1->modelFrameQ12;
                O1->slot = &TB->near[idx];
                O1->lod = lod;
                O1->model = model;
                O1->mesh = mesh;
                O1->setup = plainDrawSetup[arg1->plainSetupIndex];
                gte_stlvnl(O1->m.t);
            }
            if (arg1->drawListMask & 2) {
                DrawModel **parts;
                int k;

                O2->filter = filter;
                O2->setup = partDrawSetup[arg1->partSetupIndex];
                parts = (DrawModel **)TB->near[3];
                for (k = 0; k < 2; k++) {
                    DrawModel *p = parts[k];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O2->vertices[k] = v;
                    O2->models[k] = p;
                }
                O2->models[2] = parts[2];
                O2->models[3] = parts[7];
                O2->models[4] = parts[9];
                for (k = 0; k < 10; k++) {
                    DrawModel *p = parts[k + 2];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O2->blendSources[k] = v;
                    if (k == 0) {
                        O2->vertices[2] = v;
                    }
                    if (k == 5) {
                        O2->vertices[3] = v;
                    }
                    if (k == 7) {
                        O2->vertices[4] = v;
                    }
                }
                O2->lod = lod;
                gte_stlvnl(O2->m.t);
            } else {
                DrawModel **parts;
                DrawModel *a, *b, *c;
                void *va, *vb, *vc;
                int k;

                O3->filter = 0;
                O3->setup = 0;
                parts = (DrawModel **)TB->near[3];
                for (k = 0; k < 2; k++) {
                    DrawModel *p = parts[k];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O3->vertices[k] = v;
                    O3->models[k] = p;
                }
                O3->models[2] = parts[2];
                O3->models[3] = parts[7];
                O3->models[4] = parts[9];
                a = parts[2];
                b = parts[7];
                c = parts[9];
                if (lod == 0) {
                    va = a->mesh[0];
                    vb = b->mesh[0];
                    vc = c->mesh[0];
                } else if (lod == 1) {
                    va = a->mesh[1];
                    vb = b->mesh[1];
                    vc = c->mesh[1];
                } else {
                    va = a->mesh[2];
                    vb = b->mesh[2];
                    vc = c->mesh[2];
                }
                O3->vertices[4] = vc;
                O3->vertices[2] = va;
                O3->vertices[3] = vb;
                O3->lod = lod;
                gte_stlvnl(O3->m.t);
            }
            gte_mfc2_n(z, 27);
            z >>= lod;
            dist = model->radius >> (2 - lod);
            if (z < -dist) {
                continue;
            }
            gte_mfc2(y, 14);
            if (arg1->drawListMask & 2) {
                O2->depth = z;
            } else if (arg1->drawListMask & 4) {
                O3->depth = z;
            }
            if (z <= 0) {
                z = 1;
            }
            z = dist * h / z;
            x = (y << 16) >> 16;
            y >>= 16;
            if (dist * 16 < z) {
                z = dist * 4;
            }
            if (abs(x) > halfw + z) {
                continue;
            }
            if (abs(y) > halfh + z) {
                continue;
            }
            buildYxzRotationQ12((SVECTOR *)((char *)arg1->pose + 0x10), &m);
            if (arg1->objectFlags != 0) {
                int n = MK->count;

                MK->marks[n].id = arg1->objectFlags;
                MK->marks[n].x = x;
                MK->marks[n].y = y;
                MK->count = n + 1;
            }
            if (arg1->drawListMask & 9) {
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O1->m);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 4);
                arg2 = O1 + 1;
            } else if (arg1->drawListMask & 2) {
                if (arg1->cameraSelected != 0) {
                    int ax = cam->fB4;
                    int ay = cam->fB6;
                    u16 bx = cam->fB4;
                    int sway = (abs(ax) + abs(ay)) * 4;
                    int az;

                    if (sway > 0x1000) {
                        sway = 0x1000;
                    }
                    sway = 0x1000 - sway;
                    ax = ((s16)*(u16 *)&filter->x >> 4) * sway / 4096;
                    ay = ((s16)*(u16 *)&filter->y >> 6) * sway / 4096;
                    az = ((s16)*(u16 *)&filter->z >> 3) * sway / 4096;
                    ang.vx = bx - ax;
                    ang.vy = cam->fB6 - ay;
                    ang.vz = cam->fB8 - az;
                    buildTransposedYxzRotationQ12(&ang, &O2->m);
                    O2->m.t[0] = -cam->f2C >> (-lod + 6);
                    O2->m.t[1] = -cam->f2E >> (-lod + 6);
                    O2->m.t[2] = -cam->f30 >> (-lod + 6);
                } else {
                    gte_ldclmv(&m);
                    gte_rtir();
                    gte_stclmv(&O2->m);
                    gte_ldclmv((char *)&m + 2);
                    gte_rtir();
                    gte_stclmv((char *)&O2->m + 2);
                    gte_ldclmv((char *)&m + 4);
                    gte_rtir();
                    gte_stclmv((char *)&O2->m + 4);
                }
                gte_SetRotMatrix(rot2);
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O2->m2);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O2->m2 + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O2->m2 + 4);
                arg3 = O2 + 1;
            } else {
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O3->m);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O3->m + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O3->m + 4);
                gte_SetRotMatrix(rot2);
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O3->m2);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O3->m2 + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O3->m2 + 4);
                arg4 = O3 + 1;
            }
        } else {
            DrawModel *model;
            DrawModel **slot;

            x = dx >> 12;
            y = dy >> 12;
            z = dz >> 12;
            gte_SetRotMatrix(rot);
            gte_mtc2_2((x & 0xFFFF) | (y << 16), z, 0, 1);
            gte_rtps();
            O4->modelFlags = arg1->modelFlags;
            O4->modelFrameQ12 = arg1->modelFrameQ12;
            idx = arg1->modelIndex;
            model = TB->far[idx];
            O4->slot = &TB->far[idx];
            O4->model = model;
            gte_stMAC123(x, y, z);
            O4->x = x;
            O4->y = y;
            O4->z = z;
            gte_mfc2(z, 27);
            dist = model->radius;
            if (z < -dist) {
                continue;
            }
            gte_mfc2(y, 14);
            if (z <= 0) {
                z = 1;
            }
            z = dist * h / z;
            x = (y << 16) >> 16;
            y >>= 16;
            if (dist * 16 < z) {
                z = dist * 4;
            }
            if (abs(x) > halfw + z) {
                continue;
            }
            if (abs(y) > halfh + z) {
                continue;
            }
            arg5 = O4 + 1;
            if (arg1->objectFlags != 0) {
                int n = MK->count;

                MK->marks[n].id = arg1->objectFlags;
                MK->marks[n].x = x;
                MK->marks[n].y = y;
                MK->count = n + 1;
            }
        }
    }
    O1->lod = -1;
    O2->lod = -1;
    O3->lod = -1;
    O4->model = 0;
}

u_long *drawSceneObjects(s32 arg0, u_long *arg1, u_long *arg2, s32 *arg3)
{
    SceneDrawScratch *sp = (SceneDrawScratch *)0x1F800000;
    Unk80067380 buf0[0x60];
    DrawPlain buf1[0x41];
    DrawParts buf2[3];
    DrawParts buf3[3];
    DrawFar buf4[33];
    Unk80067380 *list = buf0;

    *arg3 = 0;
    appendExtendedSceneObjects(collectSceneObjectsAndEffects(list));
    buildSceneDrawLists(arg0, list, buf1, buf2, buf3, buf4, arg3);
    sp->orderingTable = arg1;
    sp->outputCursor = arg2;
    resolveFarModelFrames(buf4, sp);
    resolvePlainModelFrames(buf1, sp);
    blendFilteredPartVertices(buf2, sp);
    SetRotMatrix(&stageScene->viewMatrix);
    drawFarModels(buf4, sp);
    drawPlainModels(buf1, sp);
    sp->sceneTicksLow = stageScene->sceneTicks;
    drawModelParts(buf2, sp);
    drawModelParts(buf3, sp);
    return sp->outputCursor;
}
