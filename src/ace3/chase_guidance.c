#include "ace3/hud_render.h"

static int *guidancePacketLists;
static int guidancePacketBase;

typedef struct {
    LINE_F3 path[128];
    LINE_F2 line[128];
    POLY_F3 triangle[4];
} HudPrimitives;

typedef struct { int buffers[2]; int count[3]; } HudLists;
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(HudPrimitives) == 0x1450, "HUD packet allocation");
_Static_assert(__builtin_offsetof(HudPrimitives, line) == 0xC00, "HUD lines");
_Static_assert(__builtin_offsetof(HudPrimitives, triangle) == 0x1400, "HUD triangles");
_Static_assert(sizeof(HudLists) == 0x14, "HUD buffer selection and counts");
#endif

#define HUD_PRIMS ((HudPrimitives *)guidancePacketBase)

void initGuidancePackets(void)
{
    s32 i, k;

    guidancePacketLists = allocResidentBytes(sizeof(HudLists));
    for (k = 0; k < 2; k++) {
        guidancePacketBase = (int)allocResidentBytes(sizeof(HudPrimitives));
        ((HudLists *)guidancePacketLists)->buffers[k] = guidancePacketBase;
        for (i = 0; i < 128; i++) {
            setLineF3(&HUD_PRIMS->path[i]);
            (HUD_PRIMS->path + i)->r0 = 0;
            (HUD_PRIMS->path + i)->g0 = 255;
            (HUD_PRIMS->path + i)->b0 = 0;
            setSemiTrans(&HUD_PRIMS->path[i], 1);
        }
        for (i = 0; i < 128; i++) {
            setLineF2(&HUD_PRIMS->line[i]);
            setSemiTrans(&HUD_PRIMS->line[i], 1);
        }
        for (i = 0; i < 4; i++) {
            setPolyF3(&HUD_PRIMS->triangle[i]);
            (HUD_PRIMS->triangle + i)->r0 = 0;
            (HUD_PRIMS->triangle + i)->g0 = 255;
            (HUD_PRIMS->triangle + i)->b0 = 0;
            setSemiTrans(&HUD_PRIMS->triangle[i], 1);
        }
    }
}
#undef HUD_PRIMS

void drawGuidanceHud(MissionHudFrame *hudFrame)
{
    MissionActorGroup *r = &missionActorGroups[missionActorGroupIndex];
    u8 m;

    beginGuidancePackets();
    if (!(getPlayerControlFlags() & 0x240)) {
        m = r->mode;
        if (m == 0 || m == 1) {
            drawChasePathAndOffsets(hudFrame);
        } else if (m == 2 || m == 3) {
            drawChaseBarsAndDiamonds(hudFrame);
        } else if (m == 5 || m == 6) {
#ifndef REGION_INTERNATIONAL
            guidanceHudNoOp(hudFrame);
#endif
        } else if (m == 4) {
            drawRollAndPitchGuidance(hudFrame);
        }
    }
    linkGuidancePackets();
}

void beginGuidancePackets(void)
{
    int *p = guidancePacketLists;
    GameDisplayState *q = gameDisplayState;
    int *r;
    int t;

    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    t = q->displayBufferIndex;
    r = p + t;
    guidancePacketBase = *r;
}

void linkGuidancePackets(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    s32 i;

    for (i = 0; i < guidancePacketLists[2]; i++)
        addPrim(ot, &((ChasePathPacket *)guidancePacketBase)[i]);
    for (i = 0; i < guidancePacketLists[3]; i++)
        addPrim(ot, &((GuidanceLineBuffer *)guidancePacketBase)->guidanceLines[i]);
    for (i = 0; i < guidancePacketLists[4]; i++)
        addPrim(ot, &((GuidanceArrowBuffer *)guidancePacketBase)->arrowTriangles[i]);
}

void appendChasePathCorner(s32 firstXY, s32 secondXY, s32 thirdXY, s32 segmentIndex);
void appendChasePathCenter(s32 firstXY, s32 secondXY, s32 thirdXY, s32 fourthXY);
void appendGuidanceArrow(s32 markerIndex, s16 x, s16 y);

void drawChasePathAndOffsets(MissionHudFrame *hudFrame)
{
    MATRIX m;
    SVECTOR sv;
    int sxy[4];
    VECTOR v;
    VECTOR out;
    SVECTOR ang;
    long p;
    long flag;
    SceneObject *e;
    ChaseView *view;
    HudLineOrTile *l;
    s32 i;
    s32 j;
    s32 t;
    s16 d;
    s32 x;
    s32 y;
    s16 *py;

    view = hudFrame->chaseView;
    e = sceneObjectSlots[0];
    v.vx = (view->pose.position.vx - stageScene->activeCamera->positionX) >> 12;
    v.vy = (view->pose.position.vy - stageScene->activeCamera->positionY) >> 12;
    v.vz = (view->pose.position.vz - stageScene->activeCamera->positionZ) >> 12;
    if (CURRENT_MISSION == 0x19) {
        v.vx += rsin(view->pose.rotation.vy) >> 3;
        v.vz += rcos(view->pose.rotation.vy) >> 3;
    } else {
        v.vx += rsin(view->pose.rotation.vy) >> 8;
        v.vz += rcos(view->pose.rotation.vy) >> 8;
    }
    ApplyMatrixLV(&stageScene->viewMatrix, &v, &out);
    m.t[0] = out.vx;
    m.t[1] = out.vy;
    m.t[2] = out.vz;
    buildYxzRotationQ12(&view->pose.rotation, &m);
    SetMulMatrix(&stageScene->viewMatrix, &m);
    SetTransMatrix(&m);
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 3; j++) {
            sv.vx = hudLeftX[j];
            sv.vy = hudCornerY[j] - i * i * 8;
            sv.vz = -i * 0x400 + hudCornerZ[j];
            RotTransPers(&sv, &sxy[j], &p, &flag);
            if (flag < 0)
                goto next0; /* FAKE(goto): a failed projection skips the call after the inner loop; a flag would be tested again */
        }
        appendChasePathCorner(sxy[0], sxy[1], sxy[2], i);
    next0:;
    }
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 3; j++) {
            sv.vx = hudRightX[j];
            sv.vy = hudCornerY[j] - i * i * 8;
            sv.vz = -i * 0x400 + hudCornerZ[j];
            RotTransPers(&sv, &sxy[j], &p, &flag);
            if (flag < 0)
                goto next1;
        }
        appendChasePathCorner(sxy[0], sxy[1], sxy[2], i);
    next1:;
    }
    for (i = 0; i < 0x10; i++) {
        for (j = 0, py = hudEndY; j < 4; py++, j++) {
            sv.vx = hudEndX[j];
            sv.vy = *py - i * i * 8;
            sv.vz = -i * 0x400;
            RotTransPers(&sv, &sxy[j], &p, &flag);
            if (flag < 0)
                goto next2;
        }
        appendChasePathCenter(sxy[0], sxy[1], sxy[2], sxy[3]);
    next2:;
    }
    /* The moving cross uses the player offset transformed here. The
     * direction cues below use the stored relative pose. */
    ang = view->pose.rotation;
    ang.vy = 0x4000 - ang.vy;
    v.vx = (sceneObjectSlots[0]->position.vx - view->pose.position.vx) >> 12;
    v.vy = (sceneObjectSlots[0]->position.vy - view->pose.position.vy) >> 12;
    v.vz = (sceneObjectSlots[0]->position.vz - view->pose.position.vz) >> 12;
    buildYxzRotationQ12(&ang, &m);
    ApplyMatrixLV(&m, &v, &out);
    t = (angleAtan2(view->delta.pos.vx >> 12, -view->delta.pos.vz >> 12) * 2 +
         (u16)view->delta.rot.vy) & 0x3FFF;
    if (t > 0x200 && t < 0x2000) {
        if (t > 0x800) {
            if (!(stageScene->sceneTicks & 0x7F))
                startHudCueMessage(0xD);
        }
        appendGuidanceArrow(0, 0x50, 0x78);
    } else if (t >= 0x2000 && t < 0x3E00) {
        if (t < 0x3800) {
            if (!(stageScene->sceneTicks & 0x7F))
                startHudCueMessage(0xC);
        }
        appendGuidanceArrow(1, 0xF0, 0x78);
    }
    if (view->result == 1) {
        if (!(stageScene->sceneTicks & 0x7F))
            startHudCueMessage(3);
    } else {
        d = (u16)e->rotation.vx - angleAtan2(view->delta.pos.vy >> 12, -view->delta.pos.vz >> 12);
        if (d > 0x200 && view->distance > 0x800 && view->distance < 0x4000) {
            if (view->delta.pos.vz < 0 && d > 0x800) {
                if ((stageScene->sceneTicks & 0x7F) == 0x40)
                    startHudCueMessage(0xB);
            }
            appendGuidanceArrow(3, 0xA0, 0xB4);
        } else if (hudFrame->groundClearance <= 0xFFFFF || d < -0x200) {
            if ((stageScene->sceneTicks & 0x7F) == 0x40)
                startHudCueMessage(0xA);
            appendGuidanceArrow(2, 0xA0, 0x3C);
        }
    }
    x = -out.vx / 100;
    if (x > 0x40)
        x = 0x40;
    if (x < -0x40)
        x = -0x40;
    y = (-out.vy - 0x46) / 100;
    if (y > 0x40)
        y = 0x40;
    if (y < -0x40)
        y = -0x40;
    l = (HudLineOrTile *)(guidancePacketBase + 0xC00 + guidancePacketLists[3] * 16);
    l->r0 = 0;
    l->g0 = 0xFF;
    l->b0 = 0;
    l->x0 = l->x1OrWidth = x + 0xA0;
    l->y0 = 100;
    l->y1OrHeight = 0x8C;
    guidancePacketLists[3]++;
    l++;
    l->r0 = 0;
    l->g0 = 0xFF;
    l->b0 = 0;
    l->x0 = 0x8C;
    l->x1OrWidth = 0xB4;
    l->y0 = l->y1OrHeight = y + 0x78;
    guidancePacketLists[3]++;
    l++;
    l->r0 = 0;
    l->g0 = 0x40;
    l->b0 = 0;
    l->x0 = l->x1OrWidth = 0xA0;
    l->y0 = 100;
    l->y1OrHeight = 0x8C;
    guidancePacketLists[3]++;
    l++;
    l->r0 = 0;
    l->g0 = 0x40;
    l->b0 = 0;
    l->x0 = 0x8C;
    l->x1OrWidth = 0xB4;
    l->y0 = l->y1OrHeight = 0x78;
    guidancePacketLists[3]++;
}

/* Distance gates the cues. The two bars and diamond still track the
 * relative X, Y and Z offsets at close range. */
s32 drawChaseBarsAndDiamonds(MissionHudFrame *hudFrame)
{
    ChaseView *view = hudFrame->chaseView;
    SceneObject *e = sceneObjectSlots[0];
    HudLineOrTile *l;
    s32 t;
    s16 d;
    s32 v;

    if (getPlayerControlFlags() & 0x80)
        return 0;
    if (view->distance > 0x2000) {
        t = ((u16)e->rotation.vy +
             angleAtan2(view->delta.pos.vx >> 12, -view->delta.pos.vz >> 12)) & 0x3FFF;
        d = t;
        if (t >= 0x2000)
            d = t | 0xC000;
        if (d > 0x100) {
            if (d > 0x400) {
                if (!(stageScene->sceneTicks & 0x7F))
                    startHudCueMessage(0xD);
            }
            appendGuidanceArrow(0, 0x50, 0x78);
        } else if (d < -0x100) {
            if (d < -0x400) {
                if (!(stageScene->sceneTicks & 0x7F))
                    startHudCueMessage(0xC);
            }
            appendGuidanceArrow(1, 0xF0, 0x78);
        }
        if (view->delta.pos.vy > 0 && e->rotation.vx < 0) {
            if (e->rotation.vx < -0x800) {
                if ((stageScene->sceneTicks & 0x7F) == 0x40)
                    startHudCueMessage(0xA);
            }
            appendGuidanceArrow(2, 0xA0, 0x3C);
        }
        if (view->delta.pos.vy < -1 && e->rotation.vx > 0) {
            if (e->rotation.vx > 0x800) {
                if ((stageScene->sceneTicks & 0x7F) == 0x40)
                    startHudCueMessage(0xB);
            }
            appendGuidanceArrow(3, 0xA0, 0xB4);
        }
    }
    v = view->delta.pos.vx >> 12;
    v = v / 50;
    v = -v;
    if (v > 0x40)
        v = 0x40;
    if (v < -0x40)
        v = -0x40;
    l = (HudLineOrTile *)(guidancePacketBase + 0xC00 + guidancePacketLists[3] * 16);
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = v + 0xA0;
    l->y0 = 0x9C;
    l->x1OrWidth = v + 0xA0;
    l->y1OrHeight = 0xCC;
    guidancePacketLists[3]++;
    v = view->delta.pos.vy >> 12;
    v = v / 80;
    v = -v;
    if (v > 0x40)
        v = 0x40;
    if (v < -0x40)
        v = -0x40;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0x88;
    l->y0 = v + 0xB4;
    l->x1OrWidth = 0xB8;
    l->y1OrHeight = v + 0xB4;
    guidancePacketLists[3]++;
    v = view->delta.pos.vz >> 12;
    v = v / 150;
    v = -v;
    if (v > 0x18)
        v = 0x18;
    if (v < -0x18)
        v = -0x18;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = 0x9C - v;
    l->x1OrWidth = v + 0xB8;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = v + 0xB8;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = v + 0xCC;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = v + 0xCC;
    l->x1OrWidth = 0x88 - v;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0x88 - v;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = 0x9C - v;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = 0x9C;
    l->x1OrWidth = 0xB8;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xB8;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = 0xCC;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0xA0;
    l->y0 = 0xCC;
    l->x1OrWidth = 0x88;
    l->y1OrHeight = 0xB4;
    guidancePacketLists[3]++;
    l++;
    if (v == 0) {
        l->r0 = 0;
        l->g0 = 0;
        l->b0 = 0xFF;
    } else {
        l->r0 = 0;
        l->g0 = 0xFF;
        l->b0 = 0;
    }
    l->x0 = 0x88;
    l->y0 = 0xB4;
    l->x1OrWidth = 0xA0;
    l->y1OrHeight = 0x9C;
    guidancePacketLists[3]++;
    return 0;
}

#ifndef REGION_INTERNATIONAL
void guidanceHudNoOp(MissionHudFrame *hudFrame)
{
}
#endif

/* Mode 4 compares roll and pitch against separate limits. */
void drawRollAndPitchGuidance(MissionHudFrame *hudFrame)
{
    SceneObject *plane = *sceneObjectSlots;
    int angle = plane->rotation.vz;
    int pitchError;
    short offset;
    HudLineOrTile *line;

    if (angle >= 0x1C8) {
        appendGuidanceArrow(2, 0x50, 0x78);
        appendGuidanceArrow(3, 0xF0, 0x78);
    }
    if (angle < -0x1C7) {
        appendGuidanceArrow(3, 0x50, 0x78);
        appendGuidanceArrow(2, 0xF0, 0x78);
    }
    pitchError = 0x71C - (unsigned short)plane->rotation.vx;
    angle = (short)pitchError;
    if (angle >= 0xE4) {
        appendGuidanceArrow(2, 0xA0, 0x3C);
    }
    if (angle < -0xE3) {
        appendGuidanceArrow(3, 0xA0, 0xB4);
    }
    offset = (short)angleSinTable[(-angle) & 0x3FFF] >> 8;
    line = &((GuidanceLineBuffer *)guidancePacketBase)->guidanceLines[guidancePacketLists[3]];
    if ((unsigned short)(pitchError + 0xE3) >= 0x1C7) {
        line->r0 = 0x80;
        line->g0 = 0;
        line->b0 = 0;
    } else {
        line->r0 = 0;
        line->g0 = 0x80;
        line->b0 = 0;
    }
    line->x0 = 0x8C;
    line->y0 = offset + 0x78;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = offset + 0x78;
    line++;
    guidancePacketLists[3]++;
    line->r0 = 0;
    line->g0 = 0x40;
    line->b0 = 0;
    line->x0 = 0x8C;
    line->y0 = 0x78;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = 0x78;
    guidancePacketLists[3]++;
    line++;
    line->r0 = 0;
    line->g0 = 0x20;
    line->b0 = 0;
    line->x0 = 0x8C;
    line->y0 = 0x73;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = 0x73;
    guidancePacketLists[3]++;
    line++;
    line->r0 = 0;
    line->g0 = 0x20;
    line->b0 = 0;
    line->x0 = 0x8C;
    line->y0 = 0x7D;
    line->x1OrWidth = 0xB4;
    line->y1OrHeight = 0x7D;
    guidancePacketLists[3]++;
}

void appendChasePathCorner(s32 firstXY, s32 secondXY, s32 thirdXY, s32 segmentIndex)
{
    ChasePathPacket *p = &((ChasePathPacket *)guidancePacketBase)[guidancePacketLists[2]];
    s32 t = *(s32 *)&stageScene->sceneTicks; /* FAKE(var): read as a word before the stores; in place it is read as a byte after them */
    /* FAKE(var): the three words go through a walking pointer; as members
       their stores sink below the reload of the count. */
    s32 *q;

    p->r0 = 0;
    p->b0 = 0;
    p->g0 = ((t + segmentIndex) & 0xF) << 4;
    q = p->packedScreenPoints;
    *q++ = firstXY;
    *q++ = secondXY;
    *q = thirdXY;
    guidancePacketLists[2]++;
}

void appendChasePathCenter(s32 firstXY, s32 secondXY, s32 thirdXY, s32 fourthXY)
{
    ChasePathPacket *p = &((ChasePathPacket *)guidancePacketBase)[guidancePacketLists[2]];
    s32 *q;

    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    q = p->packedScreenPoints;
    *q++ = firstXY;
    *q++ = secondXY;
    *q = fourthXY;
    guidancePacketLists[2]++;
    p++;
    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    q = p->packedScreenPoints;
    *q++ = firstXY;
    *q++ = thirdXY;
    *q = fourthXY;
    guidancePacketLists[2]++;
}

void appendGuidanceArrow(s32 markerIndex, s16 x, s16 y)
{
    s8 *t = hudMarkerOffsets[markerIndex];
    GuidanceArrowTriangle *p = (GuidanceArrowTriangle *)(guidancePacketBase + 0x1400 + guidancePacketLists[4] * 20);
    HudLineOrTile *q;

    p->x0 = x;
    p->y0 = y;
    p->x1 = x + t[0];
    p->y1 = y + t[1];
    p->x2 = x + t[2];
    p->y2 = y + t[3];
    guidancePacketLists[4]++;
    q = (HudLineOrTile *)(guidancePacketBase + 0xC00 + guidancePacketLists[3] * 16);
    q->r0 = 0;
    q->g0 = 0xFF;
    q->b0 = 0;
    q->x0 = x + t[4];
    q->y0 = y + t[5];
    q->x1OrWidth = x + t[6];
    q->y1OrHeight = y + t[7];
    guidancePacketLists[3]++;
}

s32 requestObjectLeveling(s32 objectSlot)
{
    SceneObject *e = sceneObjectSlots[objectSlot];
    ObjectController *p = &objectControllers[objectSlot];

    p->pendingTurn.vz = -e->rotation.vz;
    if (p->pendingTurn.vz != 0)
        return 1;
    p->pendingTurn.vx = -e->rotation.vx;
    return p->pendingTurn.vx != 0;
}
