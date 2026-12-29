#include "ace3/model_draw.h"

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

SceneDrawEntry *collectSceneObjectsAndEffects(SceneDrawEntry *out)
{
    int i, type;
    int skip;
    int selected;
    u32 mask;
    SceneObject *p;
    WeaponProjectile *e;

    skip = stageScene->activeCamera->hiddenObjectSlot;
    selected = stageScene->activeCamera->sourceObjectSlot;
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

SceneDrawEntry *appendExtendedSceneObjects(SceneDrawEntry *arg0)
{
    s32 i;
    s32 skip = stageScene->activeCamera->hiddenObjectSlot - 0x20;
    s32 sel = stageScene->activeCamera->sourceObjectSlot;

    for (i = 0; i < 0x20; i++) {
        SceneObject *obj = extendedSceneObjects[i];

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

void buildSceneDrawLists(s32 arg0, SceneDrawEntry *arg1, void *arg2, void *arg3, void *arg4, void *arg5, s32 *arg6)
{
    MATRIX m;
    SVECTOR ang;
    StageCamera *cam;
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
                    int ax = cam->lookAngleX;
                    int ay = cam->lookAngleY;
                    u16 bx = cam->lookAngleX;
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
                    ang.vy = cam->lookAngleY - ay;
                    ang.vz = cam->lookAngleZ - az;
                    buildTransposedYxzRotationQ12(&ang, &O2->m);
                    O2->m.t[0] = -cam->boomX >> (-lod + 6);
                    O2->m.t[1] = -cam->boomY >> (-lod + 6);
                    O2->m.t[2] = -cam->boomZ >> (-lod + 6);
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
    SceneDrawEntry buf0[0x60];
    DrawPlain buf1[0x41];
    DrawParts buf2[3];
    DrawParts buf3[3];
    DrawFar buf4[33];
    SceneDrawEntry *list = buf0;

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
