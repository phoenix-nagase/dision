#include "ace3/weapon_effects.h"

PlayerFlightState *playerFlightState;

/* Reserve the first clear bit immediately. launchQueuedGunShots drains the queue later. */
s32 queueParticle(s32 flags, ObjectPose *owner, void *velocity)
{
    u32 *word;
    u32 mask;
    int base, bit;
    ParticleRequest *req;
    int i;

    word = particlePools->gunShotMasks;
    if (particlePools->requestCount >= 8)
        return 0;
    base = 0;
    while ((mask = *word) == 0xFFFFFFFF) {
        word++;
        base += 32;
        if (base >= 128)
            return 0;
    }
    bit = 0;
    while (mask & (1U << bit))
        bit++;
    *word |= 1U << bit;
    i = bit + base;
    req = &particlePools->requests[particlePools->requestCount++];
    req->slot = i;
    req->kind = 0;
    req->ownerFlags = flags;
    req->owner = owner;
    req->velocity = velocity;
    return 1;
}

s32 queueParticleKind(s32 flags, ObjectPose *owner, void *velocity, s32 kind)
{
    u32 *word;
    u32 mask;
    int base, bit;
    ParticleRequest *req;
    int i;

    word = particlePools->gunShotMasks;
    if (particlePools->requestCount >= 8)
        return 0;
    base = 0;
    while ((mask = *word) == 0xFFFFFFFF) {
        word++;
        base += 32;
        if (base >= 128)
            return 0;
    }
    bit = 0;
    while (mask & (1U << bit))
        bit++;
    *word |= 1U << bit;
    i = bit + base;
    req = &particlePools->requests[particlePools->requestCount++];
    req->slot = i;
    req->kind = kind;
    req->ownerFlags = flags;
    req->owner = owner;
    req->velocity = velocity;
    return 1;
}

/* Three angles without SVECTOR's padding word, as launchQueuedGunShots keeps them. */
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} Angles3;

void recordReplayShotLaunch(void *a, int b, int c, int d);

/* Launches every queued particle and empties the queue. Each one starts at
   its owner's position less one step of velocity; the velocity is the kind's
   muzzle speed along the owner's facing plus the queued velocity, with a
   random spread unless flag bit 16 is set and a downward bias unless bit 1
   is. A request whose kept word has bit 13 set is also reported through
   recordReplayShotLaunch. */
void launchQueuedGunShots(void)
{
    VECTOR out0;
    VECTOR out1;
    MATRIX m;
    Angles3 sv0;
    Angles3 sv1;
    ObjectPose pose;
    s32 i;
    GunShot *p;
    ObjectPose *owner;
    s32 rx;
    s32 ry;
    s32 rz;
    ParticleRequest *req;
    s32 x;
    s32 y;
    s32 z;

    req = particlePools->requests;
    for (i = 0; i < particlePools->requestCount; i++, req++) {
        owner = req->owner;
        p = &particlePools->gunShots[req->slot];
        p->ownerFlags = req->ownerFlags;
        x = owner->rotation.vx;
        y = owner->rotation.vy;
        z = owner->rotation.vz;
        sv0.vx = x;
        sv0.vy = y;
        sv0.vz = z;
        buildYxzRotationQ12((SVECTOR *)&sv0, &m);
        gte_SetRotMatrix(&m);
        switch (req->kind) {
        case 0:
            p->flags = 0x20410;
            p->life = 0x25;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1580;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x800;
            break;
        case 1:
            p->flags = 0x20820;
            p->life = 0x18;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x19C0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x990;
            break;
        case 2:
            p->flags = 0x41040;
            p->life = 0x3E;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1020;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x4C0;
            break;
        case 3:
            p->flags = 0x82080;
            p->life = 0x23;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1120;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            break;
        case 4:
            p->flags = 0x94103;
            p->life = 0x10;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x35C0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            break;
        case 5:
            p->flags = 0x98202;
            p->life = 0x10;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x2B00;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x800;
            break;
        }
        gte_ldv0(&sv0);
        gte_rtv0();
        gte_stlvnl(&out0);
        gte_ldv0(&sv1);
        gte_rtv0();
        gte_stlvnl(&out1);
        rx = ry = rz = 0;
        if (~p->flags & 0x10000) {
            rx = (0x4000 - rand()) >> 1;
            ry = (0x4000 - rand()) >> 1;
            rz = (0x4000 - rand()) >> 1;
        }
        if (~p->flags & 2) {
            ry -= 0x3332;
        }
        p->velocity.vx = (out0.vx << 7) + req->velocity->vx + rx;
        p->velocity.vy = (out0.vy << 7) + req->velocity->vy + ry;
        p->velocity.vz = (out0.vz << 7) + req->velocity->vz + rz;
        x = owner->position.vx - p->velocity.vx;
        y = owner->position.vy - p->velocity.vy;
        z = owner->position.vz - p->velocity.vz;
        p->start.vx = x;
        p->start.vy = y;
        p->start.vz = z;
        p->end.vx = x + (out1.vx << 8);
        p->end.vy = y + (out1.vy << 8);
        p->end.vz = z + (out1.vz << 8);
        if (p->ownerFlags & 0x2000) {
            pose.position.vx = p->start.vx;
            pose.position.vy = p->start.vy;
            pose.position.vz = p->start.vz;
            pose.rotation.vx = owner->rotation.vx;
            pose.rotation.vy = owner->rotation.vy;
            pose.rotation.vz = owner->rotation.vz;
            recordReplayShotLaunch((void *)(s32)req->slot, (int)&pose, (int)&p->velocity, req->kind);
        }
    }
    particlePools->requestCount = 0;
}

void recordAndEmitShotImpact(void *a0, int a1);
void recordReplayShotEnd(void *a0);

/* Advances the 128 shots of the pool at 0x15D0 by one frame, in five passes.
   1: lists the live targets (flags 0x4200 of the table at 0x800BCE5C) in the
      scratchpad as whole-unit positions, with a reach and its square per target.
   2: tests each shot's next position against every target of another side,
      first by taxicab distance and then by squared distance. A plain target
      takes the hit at once; one with flags 0x1800 is queued, up to 8.
   3: resolves the queue, with the exact segment test for a shaped target.
   4: clips each shot to the world box and to the ground of the cell or cells
      its step crosses.
   5: ages the shots, moves the survivors, applies gravity and drag, and frees
      the trail of each expired shot.
   The word at 0x38 of a shot holds its owner's
   flags; the side bits are 0x1C0 and 0x2000 marks a shot with a trail. */
typedef struct {
    s32 x, y, z;
    s32 flags;
} ShotTarget;

typedef struct {
    s32 reach;
    s32 reach2;
} ShotRange;

typedef struct {
    GunShot *shot;
    SceneObject *target;
} ShotPair;

#define TARGETS ((ShotTarget *)0x1F800000)

void updateGunShots(void)
{
    ShotRange range[64];
    u8 dead[8];
    ShotPair pairs[8];
    VECTOR at;
    VECTOR hit;
    ShotTarget *tg;
    ShotRange *rg;
    u32 *wp;
    int count;
    int pending;
    int i;
    int j;
    int n;
    WorldBounds *box;
    StageTerrain *grid;
    u16 *cells;

    tg = TARGETS;
    rg = range;
    pending = 0;
    count = 0;
    for (i = 0; i < 64; i++) {
        SceneObject *t = sceneObjectSlots[i];
        int f = t->flags;
        int x, y, z, r;

        if ((f & 0x4200) == 0x4200) {
            count++;
            x = t->position.vx;
            y = t->position.vy;
            z = t->position.vz;
            r = t->weaponHitRadius;
            x >>= 12;
            y >>= 12;
            z >>= 12;
            tg->x = x;
            tg->y = y;
            tg->z = z;
            tg->flags = f;
            tg++;
            rg->reach = r * 3;
            rg->reach2 = r * r;
            rg++;
        }
    }
    wp = particlePools->gunShotMasks;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            GunShot *s;
            int vx, vy, vz;
            int px, py, pz;
            int reach;
            int reach2;
            int own;

            if (!(mask & (1 << bit))) {
                continue;
            }
            s = &particlePools->gunShots[i + bit];
            vx = s->velocity.vx;
            vy = s->velocity.vy;
            vz = s->velocity.vz;
            j = (abs(vx) + abs(vy) + abs(vz)) >> 13;
            reach = j;
            px = (s->start.vx + vx) >> 12;
            py = (s->start.vy + vy) >> 12;
            pz = (s->start.vz + vz) >> 12;
            own = s->ownerFlags & 0x1C0;
            reach2 = j * j / 9;
            tg = TARGETS;
            rg = range;
            for (j = 0; j < count; j++, tg++, rg++) {
                SceneObject *t;
                int side = ~own & 0x1C0;
                int f = tg->flags;
                int dx, dy, dz;

                if (!(f & side)) {
                    continue;
                }
                dx = tg->x - px;
                dy = tg->y - py;
                dz = tg->z - pz;
                if (abs(dx) + abs(dy) + abs(dz) > rg->reach + reach) {
                    continue;
                }
                if (rg->reach2 + reach2 < dx * dx + dy * dy + dz * dz) {
                    continue;
                }
                t = sceneObjectSlots[f & 0x3F];
                if (!(f & 0x1800)) {
                    int sf = s->flags;
                    int id;
                    int loud;
                    int kind;

                    if (sf & 0x400) {
                        t->motionAndHitFlags |= 1;
                    } else if (sf & 0x800) {
                        t->motionAndHitFlags |= 2;
                    } else if (sf & 0x1000) {
                        t->motionAndHitFlags |= 4;
                    } else if (sf & 0x2000) {
                        t->motionAndHitFlags |= 8;
                    } else if (sf & 0x4000) {
                        t->motionAndHitFlags |= 0x10;
                    } else if (sf & 0x8000) {
                        t->motionAndHitFlags |= 0x20;
                    }
                    id = 0x1E;
                    t->hitSourceFlags = s->ownerFlags;
                    loud = 2;
                    s->start.vx = px << 12;
                    s->start.vy = py << 12;
                    s->start.vz = pz << 12;
                    s->life = 0;
                    if (j == 0) {
                        if (s->flags & 0xC0000) {
                            id = 0x2A;
                        } else {
                            id = 0x1F;
                        }
                    } else if (s->flags & 0x40000) {
                        id = 0x28;
                    } else if (s->flags & 0x80000) {
                        id = 0x29;
                        loud = 1;
                    }
                    retriggerGameSampleAtPosition(id, &s->start, loud);
                    sf = s->flags;
                    kind = 0;
                    if (sf & 0x20) {
                        kind = 1;
                    } else if (sf & 0x40) {
                        kind = 2;
                    } else if (sf & 0x80) {
                        kind = 3;
                    } else if (sf & 0x100) {
                        kind = 4;
                    } else if (sf & 0x200) {
                        kind = 5;
                    }
                    recordAndEmitShotImpact(&s->start, kind);
                } else {
                    pairs[pending].shot = s;
                    pairs[pending].target = t;
                    if (pending < 8) {
                        pending++;
                    }
                }
            }
        }
    }
    for (i = 0; i < pending; i++) {
        SceneObject *t = pairs[i].target;
        GunShot *s = pairs[i].shot;
        int f;
        int kind;
        int id;
        int loud;
        int r;

        if ((t->flags & 0x1020) == 0x1020 && (~t->modelFlags & 2)) {
            r = castSegmentAgainstObject(&s->start, &s->velocity, (CastObjectView *)t, &at, (u_long *)0x1F800000);
        } else {
            at.vx = s->start.vx;
            at.vy = s->start.vy;
            at.vz = s->start.vz;
            r = 0;
        }
        if (r > 0x7FFFFFFE) {
            continue;
        }
        f = s->flags;
        if (f & 0x400) {
            t->motionAndHitFlags |= 1;
        } else if (f & 0x800) {
            t->motionAndHitFlags |= 2;
        } else if (f & 0x1000) {
            t->motionAndHitFlags |= 4;
        }
        id = 0x1E;
        t->hitSourceFlags = s->ownerFlags;
        loud = 2;
        s->life = 0;
        f = s->flags;
        if (f & 0x20000) {
            if ((hitSurface & 0xF) == 1) {
                id = 0x23;
            }
        } else if (f & 0x40000) {
            id = 0x28;
            if ((hitSurface & 0xF) == 1) {
                id = 0x23;
            }
        } else if (f & 0x80000) {
            id = 0x29;
            loud = 1;
        }
        retriggerGameSampleAtPosition(id, &at, loud);
        f = s->flags;
        kind = 0;
        if (f & 0x20) {
            kind = 1;
        } else if (f & 0x40) {
            kind = 2;
        } else if (f & 0x80) {
            kind = 3;
        } else if (f & 0x100) {
            kind = 4;
        } else if (f & 0x200) {
            kind = 5;
        }
        recordAndEmitSurfaceShotImpact(&at, hitSurface, kind);
    }
    box = &stageScene->bounds;
    grid = &stageScene->terrain;
    wp = particlePools->gunShotMasks;
    cells = grid->tileMap;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            GunShot *s;
            int id;
            int loud;
            int edge;
            int ox, oy, oz;
            int nx, ny, nz;
            int f;
            int kind;

            if (!(mask & (1 << bit))) {
                continue;
            }
            s = &particlePools->gunShots[i + bit];
            ox = s->start.vx;
            oy = s->start.vy;
            oz = s->start.vz;
            nx = s->velocity.vx + ox;
            ny = s->velocity.vy + oy;
            nz = s->velocity.vz + oz;
            edge = 0;
            if (nx < box->minX) {
                edge = 4;
                nx = box->minX;
            }
            if (box->maxX < nx) {
                edge = 4;
                nx = box->maxX;
            }
            if (ny < box->minY) {
                edge = 3;
                ny = box->minY;
            }
            if (box->maxY < ny) {
                edge = 1;
                ny = box->maxY;
            }
            if (nz < box->minZ) {
                edge = 4;
                nz = box->minZ;
            }
            if (box->maxZ < nz) {
                edge = 4;
                nz = box->maxZ;
            }
            if (edge != 0) {
                id = 0x1E;
                s->life = 0;
                hit.vx = nx;
                hit.vy = ny;
                hit.vz = nz;
                f = s->flags;
                hitSurface = edge;
                loud = 2;
                if (f & 0x20000) {
                    if ((hitSurface & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x40000) {
                    id = 0x28;
                } else if (f & 0x80000) {
                    id = 0x29;
                    loud = 1;
                }
                retriggerGameSampleAtPosition(id, &hit, loud);
                f = s->flags;
                kind = 0;
                if (f & 0x20) {
                    kind = 1;
                } else if (f & 0x40) {
                    kind = 2;
                } else if (f & 0x80) {
                    kind = 3;
                } else if (f & 0x100) {
                    kind = 4;
                } else if (f & 0x200) {
                    kind = 5;
                }
                recordAndEmitSurfaceShotImpact(&hit, hitSurface, kind);
            } else {
                int cx0, cz0, cx1, cz1;
                int cell0, cell1;

                cx0 = (ox >> 23) + 0x80;
                cz0 = (oz >> 23) + 0x80;
                cx1 = (nx >> 23) + 0x80;
                cz1 = (nz >> 23) + 0x80;
                if (cx0 < 0) {
                    cx0 &= 7;
                }
                if (cz0 < 0) {
                    cz0 &= 7;
                }
                if (cx1 < 0) {
                    cx1 &= 7;
                }
                if (cz1 < 0) {
                    cz1 &= 7;
                }
                if (cx0 >= 0x100) {
                    cx0 = (cx0 & 7) + 0xF8;
                }
                if (cz0 >= 0x100) {
                    cz0 = (cz0 & 7) + 0xF8;
                }
                if (cx1 >= 0x100) {
                    cx1 = (cx1 & 7) + 0xF8;
                }
                if (cz1 >= 0x100) {
                    cz1 = (cz1 & 7) + 0xF8;
                }
                cell0 = cx0 + (cz0 << 8);
                cell1 = cx1 + (cz1 << 8);
                at.vx = nx;
                at.vy = ny;
                at.vz = nz;
                if (cell0 == cell1) {
                    int n = cells[cell0] & 0x1FF;
                    TerrainCell *cell;
                    int y0, y1;

                    if (n == 0) {
                        continue;
                    }
                    cell = grid->cellModels[n];
                    y0 = oy >> 12;
                    y1 = ny >> 12;
                    if (y0 < cell->collisionThresholdY && y1 < cell->collisionThresholdY) {
                        continue;
                    }
                    edge = castTerrainAtStart((s32 *)&s->start, (s32 *)&at, (s32 *)&hit, 0x1F800000);
                } else {
                    edge = castTerrainAcrossCells(&s->start, &at, &hit, 0x1F800000);
                }
                if (edge > 0x7FFFFFFE) {
                    continue;
                }
                loud = 2;
                id = 0x1E;
                f = s->flags;
                s->life = 0;
                if (f & 0x20000) {
                    if ((hitSurface & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x40000) {
                    id = 0x28;
                    if ((hitSurface & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x80000) {
                    id = 0x29;
                    loud = 1;
                }
                retriggerGameSampleAtPosition(id, &hit, loud);
                f = s->flags;
                kind = 0;
                if (f & 0x20) {
                    kind = 1;
                } else if (f & 0x40) {
                    kind = 2;
                } else if (f & 0x80) {
                    kind = 3;
                } else if (f & 0x100) {
                    kind = 4;
                } else if (f & 0x200) {
                    kind = 5;
                }
                recordAndEmitSurfaceShotImpact(&hit, hitSurface, kind);
            }
        }
    }
    wp = particlePools->gunShotMasks;
    gte_lddp(0xFA0);
    n = 0;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            GunShot *s;
            int b = 1 << bit;
            int k;
            int f;
            int vx, vy, vz;

            if (!(mask & b)) {
                continue;
            }
            k = i + bit;
            s = &particlePools->gunShots[k];
            if (--s->life < 0) {
                mask &= ~b;
                dead[n] = k;
                n++;
                continue;
            }
            vx = s->velocity.vx;
            vy = s->velocity.vy;
            vz = s->velocity.vz;
            s->start.vx += vx;
            s->start.vy += vy;
            s->start.vz += vz;
            s->end.vx += vx;
            s->end.vy += vy;
            s->end.vz += vz;
            f = ~s->flags;
            if (f & 2) {
                vy += 0x444;
            }
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (f & 1) {
                gte_mtc2(vx, 9);
                gte_mtc2(vy, 10);
                gte_mtc2(vz, 11);
                gte_gpf12();
                gte_stMAC123(vx, vy, vz);
            }
            s->velocity.vx = vx << 6;
            s->velocity.vy = vy << 6;
            s->velocity.vz = vz << 6;
        }
        *wp = mask;
    }
    for (i = 0; i < n; i++) {
        int k = dead[i];
        GunShot *shot = &particlePools->gunShots[k];

        if (shot->ownerFlags & 0x2000) {
            recordReplayShotEnd((void *)k);
        }
    }
}

#undef TARGETS

/* Projects every live particle of the pool into one of six line lists, picked
   by the particle's flag bits 4 to 8 (else the sixth); each list ends with a
   state of -1. Both ends are taken relative to the camera in 1/4096 units and
   must fit 16 bits; near particles are scaled up by 2 or 4 before the
   projection and the depths scaled back down. A depth outside 1..0x77F7
   zeroes the state, which is otherwise the remaining lifetime. */
#define ABS(v) ((v) >= 0 ? (v) : -(v))

void projectGunShotsByKind(ProjectedGunTracer *a, ProjectedGunTracer *b, ProjectedGunTracer *c,
                   ProjectedGunTracer *d, ProjectedGunTracer *e, ProjectedGunTracer *f)
{
    int i;
    int j;
    int range;
    int cx;
    int cy;
    int cz;
    u32 *bits;
    u32 mask;
    GunShot *p;
    ProjectedGunTracer *q;
    int x;
    int y;
    int z;
    int sum;
    int scale;
    int state;
    int depth;
    int screen;
    int dummy;
    VECTOR *camera;

    camera = (VECTOR *)&stageScene->activeCamera->positionX;
    cx = camera->vx;
    cy = camera->vy;
    cz = camera->vz;
    range = stageScene->activeCamera->projectionScale << 2;
    range += stageScene->activeCamera->projectionScale << 3;
    bits = particlePools->gunShotMasks;
    for (i = 0; i < 128; i += 32, bits++) {
        mask = *bits;
        if (mask == 0) {
            continue;
        }
        for (j = 0; j < 32; j++) {
            if (!(mask & (1 << j))) {
                continue;
            }
            p = &particlePools->gunShots[i + j];
            x = (p->start.vx - cx) >> 12;
            y = (p->start.vy - cy) >> 12;
            z = (p->start.vz - cz) >> 12;
            if (ABS(x) > 0x7FFF || ABS(y) > 0x7FFF || ABS(z) > 0x7FFF) {
                continue;
            }
            sum = ABS(x) + ABS(y) + ABS(z);
            if (sum > range) {
                scale = 0;
            } else if (sum > (range >> 1)) {
                scale = 1;
            } else {
                scale = 2;
            }
            x <<= scale;
            y <<= scale;
            z <<= scale;
            gte_mtc2((x & 0xFFFF) | (y << 16), 0);
            gte_mtc2(z, 1);
            x = (p->end.vx - cx) >> 12;
            y = (p->end.vy - cy) >> 12;
            z = (p->end.vz - cz) >> 12;
            if (ABS(x) > 0x7FFF || ABS(y) > 0x7FFF || ABS(z) > 0x7FFF) {
                continue;
            }
            x <<= scale;
            y <<= scale;
            z <<= scale;
            gte_mtc2((x & 0xFFFF) | (y << 16), 2);
            gte_mtc2(z, 3);
            gte_rtpt();
            /* one variable: the flag word picks the list, then it holds the
               lifetime that becomes the line's state */
            state = p->flags;
            if (state & 0x10) {
                q = a++;
            } else if (state & 0x20) {
                q = b++;
            } else if (state & 0x40) {
                q = c++;
            } else if (state & 0x80) {
                q = d++;
            } else if (state & 0x100) {
                q = e++;
            } else {
                q = f++;
            }
            state = p->life;
            gte_mfc2_n(depth, 17);
            if (depth <= 0 || depth >= 0x77F8) {
                state = 0;
            }
            depth >>= scale;
            gte_mfc2_n(screen, 12);
            q->startXY = screen;
            q->startDepth = depth;
            gte_mfc2(dummy, 12);
            gte_mfc2_n(depth, 18);
            if (depth <= 0 || depth >= 0x77F8) {
                state = 0;
            }
            depth >>= scale;
            gte_mfc2_n(screen, 13);
            q->endXY = screen;
            q->endDepth = depth;
            q->drawLife = state;
        }
    }
    a->drawLife = -1;
    b->drawLife = -1;
    c->drawLife = -1;
    d->drawLife = -1;
    e->drawLife = -1;
    f->drawLife = -1;
}

void resetParticlePools(void)
{
    ParticlePools *p = particlePools;
    int i;

    p->projectileTargetMaskHi = 0;
    p->projectileTargetMaskLo = 0;
    for (i = 0; i < 64; i++) {
        p->slots[i] = 0xFF;
        p->users[i] = 0;
        p->owners[i] = 0;
    }
    p->requestCount = 0;
    for (i = 3; i >= 0; i--)
        p->gunShotMasks[i] = 0;
    p->weaponProjectileMask = 0;
    p->delayedEffectMask = 0;
}

void allocateParticlePools(void)
{
    particlePools = allocResidentBytes(sizeof(ParticlePools));
    resetParticlePools();
}

void updateMissionProjectiles(void)
{
    launchQueuedGunShots();
    updateGunShots();
    updateWeaponProjectiles();
    tickDelayedEffects();
}

u_long *drawGunShots(u_long *ot, u_long *prim)
{
    ProjectedGunTracer buf1[129];
    ProjectedGunTracer buf2[129];
    ProjectedGunTracer buf3[129];
    ProjectedGunTracer buf4[129];
    ProjectedGunTracer buf5[129];
    ProjectedGunTracer buf6[129];
    u_long *r;

    projectGunShotsByKind(buf1, buf2, buf3, buf4, buf5, buf6);
    r = drawGun1TracerLines(buf1, ot, prim);
    r = drawGun2TracerQuads(buf2, ot, (POLY_FT4 *)r);
    r = drawGun3TracerQuads(buf3, ot, (POLY_FT4 *)r);
    r = drawGun4ProjectileQuads(buf4, ot, r);
    return drawGun6TracerQuads(buf6, ot, (POLY_FT4 *)r);
}

void setPlaybackProjectilePose(int index, int flags, ObjectPose *pose)
{
    WeaponProjectile *slot = particlePools->weaponProjectiles;

    slot += index;

    particlePools->weaponProjectileMask |= 1U << index;
    slot->modelSelector = flags;
    slot->renderFlags = flags >> 8;
    slot->positionX = pose->position.vx;
    slot->positionY = pose->position.vy;
    slot->positionZ = pose->position.vz;
    slot->pitch = pose->rotation.vx;
    slot->yaw = pose->rotation.vy;
    slot->roll = pose->rotation.vz;
}

void clearPlaybackProjectile(int index)
{
    particlePools->weaponProjectileMask &= ~(1U << index);
}

/* Starts particle `slot` of the pool stepReplayGunShots steps: marks it live, sets
   its flags and lifetime by kind, puts both ends at pos (the second pushed
   out along the facing that follows pos, by a length that depends on the
   kind) and stores the velocity. An unknown kind leaves the offset vector
   unset, as retail does. */
void launchReplayGunShot(int slot, ObjectPose *pose, VECTOR *velocity, int kind)
{
    MATRIX m;
    VECTOR out;
    SVECTOR sv;
    GunShot *e;
    u32 *mask;

    mask = particlePools->gunShotMasks;
    mask += slot >> 5;
    *mask |= 1 << (slot & 0x1F);
    buildYxzRotationQ12(&pose->rotation, &m);
    gte_SetRotMatrix(&m);
    e = &particlePools->gunShots[slot];
    switch (kind) {
    case 0:
        e->flags = 0x20410;
        e->life = 0x25;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x800;
        break;
    case 1:
        e->flags = 0x20820;
        e->life = 0x18;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x990;
        break;
    case 2:
        e->flags = 0x41040;
        e->life = 0x3E;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x4C0;
        break;
    case 3:
        e->flags = 0x82080;
        e->life = 0x23;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        break;
    case 4:
        e->flags = 0x94103;
        e->life = 0x10;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        break;
    case 5:
        e->flags = 0x98202;
        e->life = 0x10;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x800;
        break;
    }
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&out);
    e->start.vx = pose->position.vx;
    e->start.vy = pose->position.vy;
    e->start.vz = pose->position.vz;
    e->end.vx = e->start.vx + (out.vx << 8);
    e->end.vy = e->start.vy + (out.vy << 8);
    e->end.vz = e->start.vz + (out.vz << 8);
    e->velocity.vx = velocity->vx;
    e->velocity.vy = velocity->vy;
    e->velocity.vz = velocity->vz;
}

void markReplayGunShotForExpiry(int a0)
{
    GunShot *entry = &particlePools->gunShots[a0];

    entry->life = 0;
}

/* Steps the 128 particles of the pool at +0x15D0 (60 bytes each, live ones
   marked in the four mask words at +0x33D0): counts the lifetime down and
   clears the bit when it runs out, adds the velocity to the two positions,
   then, by the complement of the flag word, adds gravity (bit 1) and scales
   the velocity by 4000/4096 through GPF (bit 0). */
void stepReplayGunShots(void)
{
    u32 *mask;
    int i;
    int j;
    u32 m;

    mask = (u32 *)((char *)particlePools + 0x33D0);
    gte_mtc2(4000, 8);
    for (i = 0; i < 0x80; i += 0x20, mask++) {
        m = *mask;
        if (m == 0) {
            continue;
        }
        for (j = 0; j < 0x20; j++) {
            int bit;
            int *p;
            int flags;
            int vx;
            int vy;
            int vz;

            bit = 1 << j;
            if (!(m & bit)) {
                continue;
            }
            p = (int *)((char *)particlePools + 0x15D0 + (i + j) * 60);
            if (--p[1] < 0) {
                m &= ~bit;
                continue;
            }
            vx = p[10];
            vy = p[11];
            vz = p[12];
            p[2] += vx;
            p[3] += vy;
            p[4] += vz;
            p[6] += vx;
            p[7] += vy;
            p[8] += vz;
            flags = ~p[0];
            if (flags & 2) {
                vy += 0x444;
            }
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (flags & 1) {
                gte_mtc2(vx, 9);
                gte_mtc2(vy, 10);
                gte_mtc2(vz, 11);
                gte_gpf12();
                gte_mfc2(vx, 25);
                gte_mfc2(vy, 26);
                gte_mfc2(vz, 27);
            }
            p[10] = vx << 6;
            p[11] = vy << 6;
            p[12] = vz << 6;
        }
        *mask = m;
    }
}

void updatePlaybackProjectiles(void)
{
    stepReplayGunShots();
}

s32 getPlayerControlFlags(void)
{
    return playerFlightState->controlFlags;
}

extern u16 cameraBonusOffsets[8][2];
extern u16 cameraZeroOffsets[8][2];
extern u16 cameraNonzeroOffsets[8][2];

static inline void addCameraOffset(u16 offsets[][2], int frame)
{
    stageScene->drawOffsetX += offsets[frame][0];
    stageScene->drawOffsetY += offsets[frame][1];
    stageScene->centerOffsetX += offsets[frame][0];
    stageScene->centerOffsetY += offsets[frame][1];
}

void addCameraShake(s32 mode)
{
    int frame;

    if (stageScene->activeCamera->mode & 3) {
        frame = gameDisplayState->frameCounter & 7;
        if (mode == 1) {
            addCameraOffset(cameraBonusOffsets, frame);
        }
        if (mode == 0) {
            addCameraOffset(cameraZeroOffsets, frame);
        } else {
            addCameraOffset(cameraNonzeroOffsets, frame);
        }

        if (stageScene->drawOffsetX >= 7)
            stageScene->drawOffsetX = 6;
        if (stageScene->drawOffsetY >= 7)
            stageScene->drawOffsetY = 6;
        if (stageScene->centerOffsetX >= 7)
            stageScene->centerOffsetX = 6;
        if (stageScene->centerOffsetY >= 7)
            stageScene->centerOffsetY = 6;
    }
}

EffectHandler effectPhase0[5] = {
    updateNearMissileLaunch, updateFarMissileLaunch, updateBallisticProjectileLaunch, updateUnguidedProjectileLaunch, advanceTargetStrikeSubstate
};

EffectHandler effectPhase1[5] = {
    updateMissileLeadSlot0, updateMissileLeadSlot1, updateTerrainMissileGuidance, updateSplittingMissileGuidance, updateSplitMissileChildGuidance
};

EffectHandler effectPhase2[5] = {
    handleWeaponProjectileImpact, handleFanExplosionImpact, emitProjectileImpactAtTarget, handleRingExplosionImpact, ignoreEffectPhase
};

u16 cameraBonusOffsets[8][2] = {
    {0, 2}, {5, 6}, {6, 6}, {0, 2}, {5, 3}, {0, 2}, {6, 4}, {3, 1}
};

u16 cameraZeroOffsets[8][2] = {
    {0, 0}, {1, 0}, {1, 2}, {2, 0}, {0, 1}, {1, 2}, {0, 1}, {1, 1}
};

u16 cameraNonzeroOffsets[8][2] = {
    {0, 0}, {0, 1}, {0, 0}, {0, 1}, {0, 0}, {0, 1}, {0, 0}, {0, 1}
};
