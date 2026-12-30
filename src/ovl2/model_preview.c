#include "ovl2/menu_effects.h"

#define PREVIEW_CAM ((Ovl2Cam *)stageScene)

void *collectPreviewObjects(void *arg)
{
    PreviewDrawEntry *r = arg;
    int i;
    Ovl2Obj *e;
    StageCamera *c;
    int cur, sel;

    c = PREVIEW_CAM->activeCamera;
    cur = c->hiddenObjectSlot;
    sel = c->sourceObjectSlot;
    for (i = 0; i < 0x20; i++) {
        e = sceneObjectSlots[i];
        if ((e->flags & 0x14000) != 0x14000 || cur == i)
            continue;
        if (e->modelFlags & 1) {
            if (sel == i) {
                if (PREVIEW_CAM->activeCamera->mode & 6) {
                    r->drawFlags = 2;
                } else {
                    goto four; /* FAKE(goto): shares the single r->f4 = 4 store of both paths */
                }
            } else {
four:
                r->drawFlags = 4;
            }
        } else {
            r->drawFlags = 1;
        }
        r->modelIndex = e->modelIndex;
        r->modelFlags = e->modelFlags;
        r->modelFrameQ12 = e->modelFrameQ12;
        r->position = &e->position;
        r->markId = e->flags;
        if (e->drawListSelector == 0x2B)
            r->f6 = 3;
        else if (e->drawListSelector == 0x23)
            r->f6 = 4;
        else if (e->drawListSelector == 0x24)
            r->f6 = 5;
        else
            r->f6 = 0;
        if (sel == i)
            r->isSelected = 1;
        else
            r->isSelected = 0;
        r++;
    }
    r->modelIndex = 0xFF;
    return r;
}

extern void buildTransposedYxzRotationQ12(SVECTOR *, MATRIX *);

/* The overlay's copy of ace3's buildSceneDrawLists without the far objects: sorts
   the object list (16-byte entries ended by a 0xFF model) into the plain
   list (flags 9), the list with animated parts (flag 2) and the list of
   parts without animation, and adds screen marks. An entry further than
   0x2C000 taxicab units (in 1/1024ths) from the eye, or with no flag in 0xF,
   is dropped. Each is culled against the view by its radius projected at its
   depth. Every list ends with a marker. The flag 2 path clears the filter of
   the other list's entry, as retail does. */
typedef struct { u8 modelIndex; u8 modelFlags; u16 modelFrameQ12; u8 drawFlags; u8 isSelected; u8 f6; u8 f7; VECTOR *position; s32 markId; } DrawEntry;
typedef struct {
    char pad0[4];
    VECTOR eye;
    char pad14[0xC];
    u16 screenWidth, screenHeight;
    s16 projectionScale;
    char pad26[6];
    s16 cameraOffsetX, cameraOffsetY, cameraOffsetZ;
    char pad32[0xB4 - 0x32];
    s16 viewAngleX, viewAngleY, viewAngleZ;
} DrawCam;
extern AxisFilter *flightAxisFilter;

#define EN ((DrawEntry *)entry)
#define TB ((DrawTables *)drawTables)
#define O1 ((DrawPlain *)plainList)
#define O2 ((DrawParts *)partList)
#define O3 ((DrawParts *)alternatePartList)
#define O4 ((DrawFar *)farList)
#define MK ((DrawMarks *)drawMarks)

void buildPreviewDrawLists(int drawTables, void *entry, void *plainList, void *partList, void *alternatePartList, void *farList, int *drawMarks)
{
    MATRIX m;
    SVECTOR ang;
    DrawCam *cam;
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

    cam = (DrawCam *)PREVIEW_CAM->activeCamera;
    h = cam->projectionScale;
    lim = h << 2;
    lim += h << 3;
    eye = &cam->eye;
    rot = (MATRIX *)(stageScene + 0x4C);
    rot2 = (MATRIX *)(stageScene + 0x6C);
    halfw = (s16)cam->screenWidth >> 1;
    halfh = (s16)cam->screenHeight >> 1;
    for (; EN->modelIndex != 0xFF; entry = EN + 1) {
        VECTOR *pos = EN->position;
        int dx = pos->vx - eye->vx;
        int dy = pos->vy - eye->vy;
        int dz = pos->vz - eye->vz;
        int dist;

        x = dx >> 10;
        y = dy >> 10;
        z = dz >> 10;
        dist = abs(x) + abs(y) + abs(z);
        if (dist > 0x2C000) {
            continue;
        }
        if (EN->drawFlags & 0xF) {
            DrawModel *model;
            void *mesh;

            idx = EN->modelIndex;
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
            if (EN->drawFlags & 9) {
                O1->modelFlags = EN->modelFlags;
                O1->modelFrameQ12 = EN->modelFrameQ12;
                O1->slot = &TB->near[idx];
                O1->lod = lod;
                O1->model = model;
                O1->mesh = mesh;
                O1->setup = 0;
                gte_stlvnl(O1->m.t);
            } else if (EN->drawFlags & 2) {
                DrawModel **parts;
                int k;

                O3->filter = 0;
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
            if (EN->drawFlags & 2) {
                O2->depth = z;
            } else if (EN->drawFlags & 4) {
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
            buildYxzRotationQ12((SVECTOR *)((char *)EN->position + 0x10), &m);
            if (EN->markId != 0) {
                int n = MK->count;

                MK->marks[n].id = EN->markId;
                MK->marks[n].x = x;
                MK->marks[n].y = y;
                MK->count = n + 1;
            }
            if (EN->drawFlags & 9) {
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O1->m);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 4);
                plainList = O1 + 1;
            } else if (EN->drawFlags & 2) {
                if (EN->isSelected != 0) {
                    int ax = cam->viewAngleX;
                    int ay = cam->viewAngleY;
                    u16 bx = cam->viewAngleX;
                    int sway = (abs(ax) + abs(ay)) * 4;
                    int az;

                    if (sway > 0x1000) {
                        sway = 0x1000;
                    }
                    sway = 0x1000 - sway;
                    ax = ((s16)*(u16 *)&filter->x >> 4) * sway / 4096;
                    ay = ((s16)*(u16 *)&filter->y >> 5) * sway / 4096;
                    az = ((s16)*(u16 *)&filter->z >> 3) * sway / 4096;
                    ang.vx = bx - ax;
                    ang.vy = cam->viewAngleY - ay;
                    ang.vz = cam->viewAngleZ - az;
                    buildTransposedYxzRotationQ12(&ang, &O2->m);
                    O2->m.t[0] = -cam->cameraOffsetX >> (-lod + 6);
                    O2->m.t[1] = -cam->cameraOffsetY >> (-lod + 6);
                    O2->m.t[2] = -cam->cameraOffsetZ >> (-lod + 6);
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
                partList = O2 + 1;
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
                alternatePartList = O3 + 1;
            }
        }
    }
    O1->lod = -1;
    O2->lod = -1;
    O3->lod = -1;
    O4->model = 0;
}
#undef EN
#undef TB
#undef O1
#undef O2
#undef O3
#undef O4
#undef MK

int drawPreviewObjects(int a0, int a1, int a2, int *a3)
{
    char b20[0x400];
    DrawPlain b420[64];
    DrawParts b1220[2];
    DrawParts b1360[2];
    DrawFar b14A0[32];

    SceneDrawScratch *s = (SceneDrawScratch *)0x1F800000;
    char *q;

    *a3 = 0;
    q = b20;
    collectPreviewObjects(q);
    buildPreviewDrawLists(a0, q, b420, b1220, b1360, b14A0, a3);
    s->orderingTable = (u_long *)a1;
    s->outputCursor = (u_long *)a2;
    resolveFarModelFrames(b14A0, s);
    resolvePlainModelFrames(b420, s);
    blendFilteredPartVertices(b1220, s);
    SetRotMatrix((MATRIX *)(stageScene + 0x4C));
    drawFarModels(b14A0, s);
    drawPlainModels(b420, s);
    s->sceneTicksLow = *(unsigned short *)(stageScene + 0xC);
    drawModelParts(b1220, s);
    drawModelParts(b1360, s);
    return (int)s->outputCursor;
}

void queuePreviewFileRead(void)
{
    int buffer;

    displayScene->streamReadSlot = previewEntries[(u8)previewWorkBuffer[0x4000]].previewFile;
    buffer = streamReadListSize(&displayScene->streamReadSlot, 1);
    buffer = (int)allocResidentBytes(buffer);
    /* FAKE(expr): setting the pending flag in the argument shares the constant with the loader. */
    enqueueStreamReadList(&displayScene->streamReadSlot, OVL2_CX->assetReadPending = 1, buffer, clearAssetReadPending);
    previewWorkBuffer[0x4001] = 1;
}

extern void uploadMenuTimsAndPreparePaletteFade(int arg);

int tryInstallPreviewModel(void)
{
    int s1;
    int *t;
    char *p, *q, *r;

    if (*(unsigned char *)(previewWorkBuffer + 0x4001) != 0) {
        if (OVL2_CX->assetReadPending == 1)
            return 0;
        if (getMenuRampState(2) == 0) {
            s1 = displayScene->streamReadSlot;
            t = (int *)relocateOffsetList(*relocateOffsetList((void *)s1));
            uploadMenuTimsAndPreparePaletteFade(t[0]);
            decodeUlz((void *)t[1], previewWorkBuffer);
            *(char **)(*(char **)(stageScene + 0x250) + 0x20) = previewWorkBuffer;
            p = *(char **)(*(char **)(stageScene + 0x250) + 0x20);
            relocateOffsets((int)p, (int *)(p + 4), 6);
            r = (char *)menuGraphics;
            q = previewWorkBuffer;
            ((Ovl2Gs *)r)->previewZoom = -0x100000;
            ((Ovl2Gs *)r)->previewRotation.vx = 0xC00;
            ((Ovl2Gs *)r)->previewRotation.vy = 0x2800;
            ((Ovl2Gs *)r)->previewRotation.vz = 0;
            *(unsigned char *)(q + 0x4001) = 0;
            setMenuRamp(2, 1, 0, 0x19);
            setMenuRamp(8, 1, 0, 0x19);
            setResidentArenaCursor(s1);
            return 1;
        }
    }
    return -1;
}

int uploadScenePalette(int index)
{
    Ovl2Gs *p;
    if (index == 0) {
        p = (Ovl2Gs *)menuGraphics;
        return LoadImage(&p->paletteRect, (u_long *)p->paletteTo);
    } else if (index == 1) {
        p = (Ovl2Gs *)menuGraphics;
        return LoadImage(&p->paletteRect, (u_long *)p->paletteFrom);
    }
    return 1;
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Gs, previewZoom) == 0xFC, "view depth");
_Static_assert(__builtin_offsetof(Ovl2Gs, previewRotation) == 0x100, "view angles");
_Static_assert(__builtin_offsetof(GameDisplayState, input.held) == 0x128, "held buttons");
#endif

void updatePreviewZoomAndRotation(short a0, int a1)
{
    SVECTOR v;
    int t;

    memset(&v, 0, sizeof(v));
    if (((GameDisplayState *)gameDisplayState)->input.held & 0x200) {
        t = OVL2_GS->previewZoom;
        if (t > -0x200000)
            OVL2_GS->previewZoom = t - 0x1000;
    }
    if (((GameDisplayState *)gameDisplayState)->input.held & 0x100) {
        t = OVL2_GS->previewZoom;
        if (t < -0x80000)
            OVL2_GS->previewZoom = t + 0x1000;
    }
    if (((GameDisplayState *)gameDisplayState)->input.held & 8)
        v.vy = 0x80;
    if (((GameDisplayState *)gameDisplayState)->input.held & 4)
        v.vy = -0x80;
    if (((GameDisplayState *)gameDisplayState)->input.held & 1)
        v.vx = -0x80;
    if (((GameDisplayState *)gameDisplayState)->input.held & 2)
        v.vx = 0x80;
    applyOrientationDelta(&OVL2_GS->previewRotation, &v);
}

void setPreviewPoseAndProjectionOffset(int mode)
{
    PreviewEntry *e;
    int a, s, r;

    a = getMenuRampValue(2);
    e = &previewEntries[(unsigned char)previewWorkBuffer[0x4000]];
    s = (e->selectionFile == 0) * 2;
    if (mode == 0) {
        { int t = 0x19 - a; t = t * -(t * 0x145); r = t / 625; SetGeomOffset(r + 0x50, 0x84); }
        sceneObjectSlots[previewEntries[(unsigned char)previewWorkBuffer[0x4000]].objectIndex]->rotation.vx = 0;
        sceneObjectSlots[previewEntries[(unsigned char)previewWorkBuffer[0x4000]].objectIndex]->rotation.vy = 0x1000;
        sceneObjectSlots[previewEntries[(unsigned char)previewWorkBuffer[0x4000]].objectIndex]->rotation.vz = 0;
        PREVIEW_CAM->activeCamera->positionX = 0;
        PREVIEW_CAM->activeCamera->positionY = 0xFFF00000;
        PREVIEW_CAM->activeCamera->positionZ = 0;
    } else if (mode == 1) {
        updatePreviewZoomAndRotation(e->objectIndex, a);
        SetGeomOffset(0xA0, 0xF0);
        sceneObjectSlots[s]->rotation.vx = ((unsigned short *)menuGraphics)[0x80];
        sceneObjectSlots[s]->rotation.vy = ((unsigned short *)menuGraphics)[0x81];
        sceneObjectSlots[s]->rotation.vz = ((unsigned short *)menuGraphics)[0x82];
        PREVIEW_CAM->activeCamera->positionX = 0;
        PREVIEW_CAM->activeCamera->positionY = menuGraphics[0x3F];
        PREVIEW_CAM->activeCamera->positionZ = 0;
    } else if (mode == 2) {
        { int t = 0x19 - a; t = t * -(t * 0x145); r = t / 625; SetGeomOffset(r + 0x50, 0x84); }
        sceneObjectSlots[2]->rotation.vx = 0;
        sceneObjectSlots[2]->rotation.vy = 0x1000;
        sceneObjectSlots[2]->rotation.vz = 0;
        PREVIEW_CAM->activeCamera->positionX = 0;
        PREVIEW_CAM->activeCamera->positionY = 0xFFF00000;
        PREVIEW_CAM->activeCamera->positionZ = 0;
    }
}

/* Mode 1 brackets the preview with clipping and full-screen draw areas. */
void drawPreviewScene(int mode)
{
    typedef struct { unsigned tag; } PreviewOTEntry;
    int buf[0x82];
    RECT clip;
    RECT full;
    DR_AREA *area;
    PreviewOTEntry *entry;
    int *firstMode;
    int *secondMode;
    int offset;

    SetRotMatrix((MATRIX *)(stageScene + 0x4C));
    SetTransMatrix((MATRIX *)(stageScene + 0x4C));
    SetBackColor(*(int *)(stageScene + 0xAC), *(int *)(stageScene + 0xB0), *(int *)(stageScene + 0xB4));
    SetColorMatrix((MATRIX *)(stageScene + 0x8C));
    SetRotMatrix((MATRIX *)(stageScene + 0x4C));
    SetTransMatrix((MATRIX *)(stageScene + 0x4C));
    PREVIEW_CAM->activeCamera->screenWidth = 0x140;
    PREVIEW_CAM->activeCamera->screenHeight = 0x1E0;
    PREVIEW_CAM->activeCamera->projectionScale = 0xFA;

    if (mode == 1) {
        offset = 0x19 - getMenuRampValue(1);
        offset = offset * -(offset * 0x145);
        area = (DR_AREA *)PREVIEW_CAM->packetCursor;
        PREVIEW_CAM->packetCursor = (int)(area + 1);
        clip.y = 0x3A;
        clip.w = 0x9B;
        clip.h = 0x93;
        clip.x = offset / 625 + 0x17;
        SetDrawArea(area, &clip);
        setaddr(area, getaddr((unsigned *)PREVIEW_CAM->activeOrderingTable + 0x3F));
        entry = (PreviewOTEntry *)((unsigned *)PREVIEW_CAM->activeOrderingTable + 0x3F);
        area = (DR_AREA *)((unsigned)area & 0xFFFFFF);
        entry->tag = (entry->tag & 0xFF000000) | (unsigned)area;
    }

    firstMode = (int *)PREVIEW_CAM->packetCursor;
    PREVIEW_CAM->packetCursor = (int)firstMode + 0xC;
    SetDrawMode((DR_MODE *)firstMode, 0, 0, 0, 0);
    addPrim((int *)PREVIEW_CAM->activeOrderingTable + 1, firstMode);

    secondMode = (int *)drawPreviewObjects((int)(stageScene + 0x244),
                                       (int)((int *)PREVIEW_CAM->activeOrderingTable + 1), PREVIEW_CAM->packetCursor, buf);
    PREVIEW_CAM->packetCursor = (int)secondMode + 0xC;
    SetDrawMode((DR_MODE *)secondMode, 0, 1, 0, 0);
    addPrim((int *)PREVIEW_CAM->activeOrderingTable, secondMode);

    if (mode == 1) {
        area = (DR_AREA *)PREVIEW_CAM->packetCursor;
        PREVIEW_CAM->packetCursor = (int)(area + 1);
        full.x = 0;
        full.y = 0;
        full.w = 0x140;
        full.h = 0x1E0;
        SetDrawArea(area, &full);
        setaddr(area, getaddr((unsigned *)PREVIEW_CAM->activeOrderingTable));
        entry = (PreviewOTEntry *)PREVIEW_CAM->activeOrderingTable;
        area = (DR_AREA *)((unsigned)area & 0xFFFFFF);
        entry->tag = (entry->tag & 0xFF000000) | (unsigned)area;
    }
}

#undef PREVIEW_CAM

void initPreviewList(void)
{
    previewWorkBuffer = (char *)allocResidentBytes(0x4008);
    previewWorkBuffer[0x4000] = 0;
    previewWorkBuffer[0x4001] = 1;
    previewWorkBuffer[0x4002] = 0;
    previewWorkBuffer[0x4003] = 0;
    allocateOverlaySceneBuffers();
    initOverlaySceneCamera();
    queuePreviewFileRead();
    uploadMenuTimBundleWithScratchSize(menuGraphics[0x29], 0x10000);
    resetDrawSlotOffset(2, 0x14);
    setActiveDrawSlotMask(2, 0x100000);
    resetDrawSlotOffset(0, 9);
    resetDrawSlotOffset(0, 0xC);
    resetDrawSlotOffset(0, 0xA);
    resetDrawSlotOffset(0, 0xE);
    resetDrawSlotOffset(0, 8);
    setActiveDrawSlotMask(0, 0x5701);
    panelMenuState[1] = 1;
    setMenuRamp(2, 0, 0, 0);
    setDrawSelectionByte(1, 0);
    sceneObjectSlots[0]->flags = 0;
    sceneObjectSlots[2]->flags = 0;
    sceneObjectSlots[0]->modelIndex = 2;
    sceneObjectSlots[2]->modelIndex = 2;
    sceneObjectSlots[0]->modelFlags |= 1;
    sceneObjectSlots[0]->position.vx = 0;
    sceneObjectSlots[0]->position.vy = 0;
    sceneObjectSlots[0]->position.vz = 0;
    sceneObjectSlots[0]->rotation.vx = 0;
    sceneObjectSlots[0]->rotation.vy = 0x1000;
    sceneObjectSlots[0]->rotation.vz = 0x1000;
    sceneObjectSlots[2]->position.vx = 0;
    sceneObjectSlots[2]->position.vy = 0;
    sceneObjectSlots[2]->position.vz = 0;
    sceneObjectSlots[2]->rotation.vx = 0;
    sceneObjectSlots[2]->rotation.vy = 0x1000;
    sceneObjectSlots[2]->rotation.vz = 0x1000;
    ((Ovl2Cam *)stageScene)->activeCamera->hiddenObjectSlot = 1;
}

void waitForPreviewListModel(void)
{
    Ovl2Obj **objects;

    if (tryInstallPreviewModel() == 1) {
        ((unsigned char *)panelMenuState)[1] = 2;
        setMenuRamp(1, 1, 0, 0x19);
        setMenuRamp(3, 1, 0, 0x19);
        setMenuRamp(0xB, 1, 0, 0x19);
        setMenuRamp(5, 1, 0, 0x19);
        setMenuRamp(8, 1, 0, 0x19);
    }

    objects = sceneObjectSlots;
    objects[2]->flags |= 0x1C000;
    objects[0]->flags = 0;
    setDrawSelectionByte(1, 0);
    setDrawSelectionByte(3, 0);
    setDrawSelectionByte(2, 0);
    setDrawSelectionByte(4, 0);
}

#define PAD_HELD (*(int *)(gameDisplayState + 0x128))
#define PAD_HIT (*(int *)(gameDisplayState + 0x12C))
/* The index into previewEntries, and how the list was left (1 or 2). */
#define LIST_SEL (*(u8 *)(previewWorkBuffer + 0x4000))
#define LIST_LEFT (*(u8 *)(previewWorkBuffer + 0x4003))
/* The 0x40-entry ordering table at 0x10 of what stageScene points to. */
#define VIEW_OT (*(u_long **)(stageScene + 0x10))
#define MAIN_OT (*(u_long **)((char *)menuGraphics + 8))

/* State step over the preview list: two pad bits move the selection
 * (the 0x30 limit is one past the table), 0x10 loads the entry's file if it has one and leaves with 1,
 * 0x20 leaves with 2; the view's ordering table is cleared and linked into
 * entry 3 of the main one each pass. */
void updatePreviewList(void)
{
    int r;

    setDrawSelectionByte(1, 0);
    if (PAD_HELD & 4) {
        setDrawSelectionByte(2, 1);
    } else {
        setDrawSelectionByte(2, 0);
    }
    if (PAD_HELD & 8) {
        setDrawSelectionByte(3, 1);
    } else {
        setDrawSelectionByte(3, 0);
    }
    if (OVL2_GS->records[0][8].phase == 2) {
        setDrawSelectionByte(4, 1);
    } else {
        setDrawSelectionByte(4, 0);
    }
    if (PAD_HIT & 8) {
        if (LIST_SEL < 0x30) {
            LIST_SEL++;
        }
        queuePreviewFileRead();
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
    }
    if (PAD_HIT & 4) {
        if (LIST_SEL != 0) {
            LIST_SEL--;
        }
        queuePreviewFileRead();
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
    }
    if ((PAD_HIT & 0x10) && !(PAD_HELD & 0x2F)) {
        if (previewEntries[LIST_SEL].selectionFile != 0) {
            displayScene->streamReadSlot = previewEntries[LIST_SEL].selectionFile;
            r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
            /* FAKE(expr): the store of 1 to 0x44 is made while the arguments are
             * set up, sharing the constant with the second one */
            enqueueStreamReadList(&displayScene->streamReadSlot, OVL2_CX->assetReadPending = 1, r, clearAssetReadPending);
        }
        panelMenuState[1] = 3;
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(3, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
        LIST_LEFT = 1;
    }
    tryInstallPreviewModel();
    ClearOTagR(VIEW_OT, 0x40);
    setaddr(VIEW_OT, getaddr(&MAIN_OT[3]));
    setaddr(&MAIN_OT[3], &VIEW_OT[0x3F]);
    setPreviewPoseAndProjectionOffset(0);
    drawPreviewScene(1);
    if ((PAD_HIT & 0x20) && !(PAD_HELD & 0x5F)) {
        panelMenuState[1] = 3;
        setMenuRamp(8, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(3, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
        LIST_LEFT = 2;
    }
}

void finishPreviewListExit(void)
{
    unsigned char t;

    if (getMenuRampState(2) == 0) {
        t = LIST_LEFT;
        if (t == 1) {
            panelMenuState[1] = 4;
            setActiveDrawSlotMask(2, 0x200000);
            return;
        }
        if (t == 2) {
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            setResidentArenaCursor((int)previewWorkBuffer);
        }
    } else {
        ClearOTagR(VIEW_OT, 0x40);
        setaddr(VIEW_OT, getaddr(&MAIN_OT[3]));
        setaddr(&MAIN_OT[3], &VIEW_OT[0x3F]);
        setPreviewPoseAndProjectionOffset(0);
        drawPreviewScene(1);
    }
}

void installPreviewSelection(void)
{
    DisplayScene *state;
    int *rec;
    int *t;
    SecondaryStageTables *tables;
    s32 **list;
    int i;
    int a;
    Ovl2Obj **objects;

    if (previewEntries[LIST_SEL].selectionFile == 0) {
        panelMenuState[1] = 5;
        uploadScenePalette(0);
        return;
    }
    if (OVL2_CX->assetReadPending == 0) {
        a = displayScene->streamReadSlot;
        *(int *)(previewWorkBuffer + 0x4004) = a;
        rec = (int *)relocateOffsetList((void *)a);
        state = displayScene;
        i = 0;
        setResidentArenaCursor(rec[3]);
        uploadMenuTimBundleWithScratchSize(rec[2], 0x10000);
        setResidentArenaCursor(rec[2]);
        t = (int *)allocResidentBytes(0x10000);
        decodeUlz((void *)rec[0], t);
        tables = &state->secondary;
        tables->records = relocateOffsetList(t);
        for (; i < *t; i++) {
            list = tables->records;
            relocateOffsets((int)list[i], list[i] + 1, 6);
        }
        objects = sceneObjectSlots;
        tables->effects = (WeaponMountOffsets *)rec[1];
        ((Ovl2Cam *)stageScene)->nearModels[3] = (int)displayScene->secondary.records;
        objects[0]->flags |= 0x1C000;
        objects[2]->flags = 0;
        panelMenuState[1] = 5;
    }
}

void updateInteractivePreview(void)
{
    ClearOTagR(VIEW_OT, 0x40);
    setaddr(VIEW_OT, getaddr(&MAIN_OT[3]));
    setaddr(&MAIN_OT[3], &VIEW_OT[0x3F]);
    if ((PAD_HIT & 0x20) && !(PAD_HELD & 0x5F)) {
        panelMenuState[1] = 6;
    } else {
        setPreviewPoseAndProjectionOffset(1);
        drawPreviewScene(0);
    }
}

void restorePreviewList(void)
{
    char *q;
    Ovl2Obj **objects;

    setActiveDrawSlotMask(2, 0x100000);
    q = previewWorkBuffer;
    if (previewEntries[LIST_SEL].selectionFile != 0) {
        objects = sceneObjectSlots;
        objects[0]->flags = 0;
        objects[2]->flags |= 0x1C000;
        setResidentArenaCursor(*(int *)(q + 0x4004));
        OVL2_GS->previewZoom = -0x100000;
        OVL2_GS->previewRotation.vx = 0xC00;
        OVL2_GS->previewRotation.vy = 0x2800;
        OVL2_GS->previewRotation.vz = 0;
        queuePreviewFileRead();
        panelMenuState[1] = 1;
    } else {
        setMenuRamp(2, 1, 0, 0x19);
        setMenuRamp(1, 1, 0, 0x19);
        setMenuRamp(3, 1, 0, 0x19);
        setMenuRamp(0xB, 1, 0, 0x19);
        setMenuRamp(5, 1, 0, 0x19);
        setMenuRamp(8, 1, 0, 0x19);
        panelMenuState[1] = 2;
    }
}
