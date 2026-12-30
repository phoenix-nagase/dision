#include "ace3/hud_render.h"

Reticle reticle;
int *targetPacketLists;
int targetPacketBase;
PrimaryObjectBinding *primaryObjectBindings;

/* Allocates the two marker packet buffers and presets every packet: 0x40 green
 * lines, 0x80 green three-point lines, 0x40 and 4 sprites, all semi-transparent. */
void initTargetHudPackets(void)
{
    /* The packet buffer behind targetPacketBase, by its primitive types. */
    typedef struct {
        u_long tag;
        u_long tpage;
        LINE_F2 linesF2[0x40];
        TargetLinePacket linesF3[0x80];
        SPRT labelAndIconSprites[0x40];
        SPRT distanceDigits[4];
    } Queue;
    /* What targetPacketLists points to: the two buffers, then a count per packet run. */
    typedef struct { int buf[2]; int n[4]; } Lists;
#define QUEUE ((Queue *)targetPacketBase)
    void resetTargetMarkers(void);
    void resetLockReticle(void);
    s32 i;
    s32 j;

    targetPacketLists = allocResidentBytes(0x18);
    for (i = 0; i < 2; i++) {
        targetPacketBase = (int)allocResidentBytes(0x1558);
        ((Lists *)targetPacketLists)->buf[i] = targetPacketBase;
        for (j = 0; j < 0x40; j++) {
            setLineF2(&QUEUE->linesF2[j]);
            (QUEUE->linesF2 + j)->r0 = 0;
            (QUEUE->linesF2 + j)->g0 = 0xFF;
            (QUEUE->linesF2 + j)->b0 = 0;
            setSemiTrans(&QUEUE->linesF2[j], 1);
        }
        for (j = 0; j < 0x80; j++) {
            setLineF3((LINE_F3 *)&QUEUE->linesF3[j]);
            ((LINE_F3 *)&QUEUE->linesF3[j])->r0 = 0;
            ((LINE_F3 *)&QUEUE->linesF3[j])->g0 = 0xFF;
            ((LINE_F3 *)&QUEUE->linesF3[j])->b0 = 0;
            setSemiTrans(&QUEUE->linesF3[j], 1);
        }
        for (j = 0; j < 0x40; j++) {
            setSprt(&QUEUE->labelAndIconSprites[j]);
            QUEUE->labelAndIconSprites[j].clut = 0x7F9B;
            setSemiTrans(&QUEUE->labelAndIconSprites[j], 1);
        }
        for (j = 0; j < 4; j++) {
            setSprt(&QUEUE->distanceDigits[j]);
            QUEUE->distanceDigits[j].clut = 0x7F98;
            setSemiTrans(&QUEUE->distanceDigits[j], 1);
        }
        setlen(QUEUE, 1);
        QUEUE->tpage = 0xE1000636;
    }
    resetTargetMarkers();
    resetLockReticle();
#undef QUEUE
}

void updateTargetHud(void)
{
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
    s32 override = getPlayerWeaponOverride();
    s32 alternate = shouldUseAlternateWeapon();
    s32 weapon;

    if (override != -1)
        weapon = override;
    else if (!alternate)
        weapon = gameDisplayState->primaryWeaponId;
    else
        weapon = gameDisplayState->alternateWeaponId;
    if (weapon == 5 || weapon == 6 || weapon == 9) {
#else
    if (gameDisplayState->primaryWeaponId == 5 || gameDisplayState->primaryWeaponId == 6 || gameDisplayState->primaryWeaponId == 9
        || (shouldUseAlternateWeapon() == 1 && (gameDisplayState->alternateWeaponId == 5 || gameDisplayState->alternateWeaponId == 6 || gameDisplayState->alternateWeaponId == 9))) {
#endif
        sharedHudState.showBallisticImpact = 1;
    } else {
        sharedHudState.showBallisticImpact = 0;
    }
    updateTargetMarkerStates();
    updateLockReticle();
}

void drawTargetHud(MissionHudFrame *hudFrame)
{
    beginTargetHudPackets();
    drawTargetMarkers();
    drawLockReticle();
    linkTargetHudPackets();
}

void beginTargetHudPackets(void)
{
    int *p = targetPacketLists;
    GameDisplayState *q = gameDisplayState;
    int *r;
    int t;

    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    t = q->displayBufferIndex;
    r = p + t;
    targetPacketBase = *r;
}

void linkTargetHudPackets(void)
{
    u_long *ot = stageScene->activeOrderingTable;
    s32 i;

    for (i = 0; i < targetPacketLists[2]; i++)
        addPrim(ot, &((TargetHudPackets *)targetPacketBase)->linesF2[i]);
    for (i = 0; i < targetPacketLists[3]; i++)
        addPrim(ot, &((TargetHudPackets *)targetPacketBase)->linesF3[i]);
    for (i = 0; i < targetPacketLists[4]; i++)
        addPrim(ot, &((TargetHudPackets *)targetPacketBase)->labelAndIconSprites[i]);
    for (i = 0; i < targetPacketLists[5]; i++)
        addPrim(ot, &((TargetHudPackets *)targetPacketBase)->distanceDigits[i]);
    addPrim(ot, targetPacketBase);
}

void resetTargetMarkers(void)
{
    s32 i;

    for (i = 0; i < 0x40; i++) {
        TargetMarkerSlot *p = targetMarkerSlots[i];
        if (p != 0) {
            p->markerState = 0;
            p->reticleRequestStatus = 0;
            p->markerSize = 0;
            p->projectedX = 0;
            p->projectedY = 0;
        }
    }
}

void updateTargetMarkerStates(void)
{
    SharedHudState *c;
    SharedHudState *d;
    u8 *u;
    TargetMarkerSlot *o;
    ObjectSlotState *e;
    s32 i;

    c = &sharedHudState;
    c->lockedTargetSlot = 0xFF;
    i = 2;
    d = c;
    u = &reticle.slot;
    for (; i < 0x40; i++) {
        o = targetMarkerSlots[i];
        e = objectSlotState[i];
        if (o == 0)
            continue;
        o->markerState = 0;
        if (e == 0)
            continue;
        if (~*(s32 *)sceneObjectSlots[i] & 0x4000)
            continue;
        if (!(objectSlotFlags[i] & 0x1000))
            continue;
        if (o->markerStyleFlags == 0)
            continue;
        if (~e->projectionFlags & 0x20000)
            continue;
        if (~*(s32 *)e & 1)
            continue;
        o->markerState = 1;
        if (c->targetSlot == i) {
            o->markerState = 2;
            if (!(~*(s32 *)sceneObjectSlots[i] & 0x40))
                continue;
            if (!(*(s32 *)e & 8))
                continue;
            if (!(objectSlotFlags[i] & 0x4000))
                continue;
            if (!(~*(s32 *)missionPhaseState & 4))
                continue;
            if (d->showBallisticImpact != 0)
                continue;
            if (o->reticleRequestStatus == 0 || reticle.slot != i) {
                o->reticleRequestStatus = tryStartLockReticle(i);
            } else if (u[-1] == 2) {
                o->markerState = 3;
                d->lockedTargetSlot = i;
            } else if (u[-1] == 0) {
                o->reticleRequestStatus = 0;
            }
        } else {
            if (o->reticleRequestStatus != 0 && reticle.slot == i)
#ifdef REGION_INTERNATIONAL
                o->reticleRequestStatus = cancelLockReticle();
#else
                o->reticleRequestStatus = cancelLockReticle(o->reticleRequestStatus);
#endif
        }
    }
}

s32 drawHeadingArrow(s32 slot);
void drawTargetIcon(s32 kind, s32 x, s32 y);
HudMarkerResult drawBoxMarker(s32 slot, u32 colour);
HudMarkerResult drawHexMarker(s32 slot, u32 colour);
HudMarkerResult drawDiagonalMarker(s32 slot, u32 colour);

void drawTargetLabel(s32, s32, s32);
void drawSmallTargetLabel(s32, s32, s32);

void drawTargetMarkers(void)
{
    s32 i;
    TargetMarkerSlot *m;
    ObjectSlotState *d;
#ifdef REGION_INTERNATIONAL
    s32 colour = 0xFF00;
#else
    s32 colour;
#endif
    s16 x0, x1, y0, y1;
    s32 dist;
    s32 tens, hundreds;
    SPRT *spr;

    for (i = 0; i < 0x40; i++) {
        if (!(objectSlotFlags[i] & 0x1000)) {
            continue;
        }
        m = targetMarkerSlots[i];
        if (m == 0) {
            continue;
        }
        if (m->markerState == 0) {
            continue;
        }
        if (m->markerState == 1) {
            colour = 0xFF00;
        } else if (m->markerState == 2) {
            colour = 0;
            if (sharedHudState.timerFrames & 2) {
                colour = 0x40FF40;
            }
        } else if (m->markerState == 3) {
            colour = 0xFF;
        }
        if ((objectSlotFlags[i] & 0x40000) && m->iconKind != 1) {
            x0 = m->projectedX - m->markerSize;
            x1 = m->projectedX + m->markerSize;
            y0 = m->projectedY - 4;
            y1 = m->projectedY - 4;
        } else {
            x0 = m->projectedX - m->markerSize;
            x1 = m->projectedX + m->markerSize;
            y0 = m->projectedY - m->markerSize - 4;
            y1 = m->projectedY + m->markerSize;
        }
        if (m->markerState != 1) {
            d = objectSlotState[i];
            if (d == 0) {
                continue;
            }
            if (objectSlotFlags[i] & 0x400) {
                drawHeadingArrow(i);
            }
            dist = d->playerDistance >> 2;
            spr = &((TargetHudPackets *)targetPacketBase)->distanceDigits[targetPacketLists[5]];
            setHudDigitSprite(dist / 1000, x1 + 2, y1, 2, spr, 0);
            targetPacketLists[5]++;
            spr++;
            hundreds = dist / 100;
            setHudDigitSprite(hundreds % 10, x1 + 7, y1, 2, spr, 0);
            targetPacketLists[5]++;
            spr++;
            tens = dist / 10;
            setHudDigitSprite(tens % 10, x1 + 0xC, y1, 2, spr, 0);
            targetPacketLists[5]++;
            spr++;
            setHudDigitSprite(dist % 10, x1 + 0x11, y1, 2, spr, 0);
            targetPacketLists[5]++;
            drawTargetLabel(m->labelIndex, x0, y0);
        }
#ifndef REGION_INTERNATIONAL
        if (m->smallLabelIndex != 0xFF) {
            drawSmallTargetLabel(m->smallLabelIndex, x1, y0);
        }
#endif
        if (m->iconKind == 1) {
            drawTargetIcon(m->iconKind, x0, y1);
        } else if (m->iconKind == 2) {
            drawTargetIcon(m->iconKind, x0, y1);
        } else if (m->iconKind == 3) {
            colour = 0xFF4000;
            drawTargetLabel(m->labelIndex, x0, y0);
            drawTargetIcon(m->iconKind, x0, y1);
        }
        if ((objectSlotFlags[i] & 0x40000) && m->markerState == 1) {
            drawTargetLabel(m->labelIndex, x0, y0);
            continue;
        }
        if (missionPhaseState->eventFlags & 4) {
            drawDiagonalMarker(i, colour);
        } else {
            switch (m->markerStyleFlags & 0xF) {
            case 1:
                drawBoxMarker(i, colour);
                break;
            case 2:
                drawHexMarker(i, colour);
                break;
            case 3:
                drawDiagonalMarker(i, colour);
                break;
            }
        }
    }
}

/* Queues the target marker for entity idx: two L shapes, or four corner
 * brackets, as three-point lines. Japan returns 1 when there is nothing to draw;
 * retail sets no return value on the drawing paths. */
HudMarkerResult drawBoxMarker(s32 idx, u32 colour)
{
    s32 v[4];
    TargetMarkerSlot *box;
    ObjectSlotState *o;
    LINE_F3 *p;
    s32 d;

    colour |= 0x4A000000;
    box = targetMarkerSlots[idx];
    if (box == 0 || (o = objectSlotState[idx]) == 0) {
        return HUD_MARKER_STATUS(1);
    }
    d = box->markerSize >> 2;
    v[0] = box->projectedX - box->markerSize;
    v[1] = box->projectedX + box->markerSize;
    v[2] = box->projectedY - box->markerSize;
    v[3] = box->projectedY + box->markerSize;
    if (o->trackingFlags & 0x100) {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((TargetHudPackets *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[0];
        p->x2 = v[1];
        p->y0 = v[3];
        p->y1 = p->y2 = v[2];
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[1];
        p->x2 = v[0];
        p->y0 = v[2];
        p->y1 = p->y2 = v[3];
        counts[3]++;
    } else {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((TargetHudPackets *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[0]) + d;
        p->y0 = p->y1 = p->y2 = v[2];
        p->y2 += d;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->y0 = p->y1 = p->y2 = v[2];
        p->y2 += d;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[0]) + d;
        p->y0 = p->y1 = p->y2 = v[3];
        p->y2 -= d;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->y0 = p->y1 = p->y2 = v[3];
        p->y2 -= d;
        counts[3]++;
    }
}

/* PROTO: Japan returns 1 for a missing target. The drawing paths leave no result and the caller ignores it. */
HudMarkerResult drawHexMarker(s32 idx, u32 colour)
{
    s32 v[8];
    TargetMarkerSlot *box;
    ObjectSlotState *o;
    LINE_F3 *p;
    s32 d;
    int e, f;

    colour |= 0x4A000000;
    box = targetMarkerSlots[idx];
    if (box == 0 || (o = objectSlotState[idx]) == 0) {
        return HUD_MARKER_STATUS(1);
    }
    d = box->markerSize >> 2;
    e = box->markerSize >> 3;
    f = (e * 9) >> 2;
    v[0] = box->projectedX - box->markerSize;
    v[1] = box->projectedX;
    v[2] = box->projectedX + box->markerSize;
    v[4] = box->projectedY - box->markerSize;
    v[5] = box->projectedY - (box->markerSize >> 1);
    v[6] = box->projectedY + (box->markerSize >> 1);
    v[7] = box->projectedY + box->markerSize;
    if (o->trackingFlags & 0x100) {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((TargetHudPackets *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = v[0];
        p->x1 = v[1];
        p->x2 = v[2];
        p->y0 = v[5];
        p->y1 = v[4];
        p->y2 = v[5];
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[0];
        p->x2 = v[1];
        p->y0 = v[5];
        p->y1 = v[6];
        p->y2 = v[7];
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = v[2];
        p->x2 = v[1];
        p->y0 = v[5];
        p->y1 = v[6];
        p->y2 = v[7];
        counts[3]++;
    } else {
        int *counts = targetPacketLists;

        p = (LINE_F3 *)&((TargetHudPackets *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->x2 += d;
        p->y1 = v[4];
        p->y0 = p->y2 = v[4] + e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[0];
        p->x2 += d;
        p->y0 = (p->y1 = p->y2 = v[5]) + f;
        p->y2 -= e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[0];
        p->x2 += d;
        p->y0 = (p->y1 = p->y2 = v[6]) - f;
        p->y2 += e;
        counts[3]++;
        p = (LINE_F3 *)&((TargetHudPackets *)targetPacketBase)->linesF3[counts[3]];
        *(u_long *)&p->r0 = colour;
        p->x0 = (p->x1 = p->x2 = v[1]) - d;
        p->x2 += d;
        p->y1 = v[7];
        p->y0 = p->y2 = v[7] - e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[2];
        p->x2 -= d;
        p->y0 = (p->y1 = p->y2 = v[5]) + f;
        p->y2 -= e;
        counts[3]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = p->x1 = p->x2 = v[2];
        p->x2 -= d;
        p->y0 = (p->y1 = p->y2 = v[6]) - f;
        p->y2 += e;
        counts[3]++;
    }
}

/* PROTO: Japan returns 1 for a missing target. The drawing paths leave no result and the caller ignores it. */
HudMarkerResult drawDiagonalMarker(s32 idx, u32 colour)
{
    s32 v[4];
    TargetMarkerSlot *box;
    ObjectSlotState *o;
    LINE_F2 *p;
    s32 d;
    int *counts;

    colour |= 0x42000000;
    box = targetMarkerSlots[idx];
    if (box == 0 || (o = objectSlotState[idx]) == 0) {
        return HUD_MARKER_STATUS(1);
    }
    d = box->markerSize >> 2;
    v[0] = box->projectedX - box->markerSize;
    v[1] = box->projectedX + box->markerSize;
    v[2] = box->projectedY - box->markerSize;
    v[3] = box->projectedY + box->markerSize;
    counts = targetPacketLists;
    p = &((TargetHudPackets *)targetPacketBase)->linesF2[counts[2]];
    *(u_long *)&p->r0 = colour;
    p->x0 = v[0];
    p->x1 = v[0] + d;
    p->y0 = v[2];
    p->y1 = v[2] + d;
    counts[2]++;
    p++;
    *(u_long *)&p->r0 = colour;
    p->x0 = v[1];
    p->x1 = v[1] - d;
    p->y0 = v[2];
    p->y1 = v[2] + d;
    counts[2]++;
    p++;
    *(u_long *)&p->r0 = colour;
    p->x0 = v[0];
    p->x1 = v[0] + d;
    p->y0 = v[3];
    p->y1 = v[3] - d;
    counts[2]++;
    p++;
    *(u_long *)&p->r0 = colour;
    p->x0 = v[1];
    p->x1 = v[1] - d;
    p->y0 = v[3];
    p->y1 = v[3] - d;
    counts[2]++;
    p++;
    if (o->trackingFlags & 0x20) {
        int crossSize = box->markerSize >> 3;

        *(u_long *)&p->r0 = colour;
        p->x0 = v[0] - crossSize;
        p->x1 = v[0] + crossSize;
        p->y0 = v[2] + crossSize;
        p->y1 = v[2] - crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = v[1] - crossSize;
        p->x1 = v[1] + crossSize;
        p->y0 = v[2] - crossSize;
        p->y1 = v[2] + crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = v[0] - crossSize;
        p->x1 = v[0] + crossSize;
        p->y0 = v[3] - crossSize;
        p->y1 = v[3] + crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        p->x0 = v[1] - crossSize;
        p->x1 = v[1] + crossSize;
        p->y0 = v[3] + crossSize;
        p->y1 = v[3] - crossSize;
        counts[2]++;
        p++;
        *(u_long *)&p->r0 = colour;
        *(u_long *)&p->x0 = *(u_long *)&box->projectedX;
        *(u_long *)&p->x1 = *(u_long *)&box->projectedX;
        counts[2]++;
    }
}

s32 drawHeadingArrow(s32 slot)
{
    TargetMarkerSlot *o = targetMarkerSlots[slot];
    s16 pt[6];
    s32 ang;
    s32 s;
    s32 c;
    s32 h;
    s32 i;
    s32 dx;
    s32 dy;
    s16 *q;
    s32 x;
    s32 y;
    LINE_F2 *p;

    if (o == 0)
        return 1;
    ang = (u16)sceneObjectSlots[slot]->rotation.vy - (u16)stageScene->activeCamera->angleY;
    s = angleSinTable[ang & 0x3FFF];
    c = angleSinTable[(ang & 0x3FFF) + 0x1000];
    h = (s16)o->markerSize >> 1;
    dx = ((c - s) * h) >> 14;
    dy = ((s + c) * h) >> 14;
    q = pt;
    pt[0] = 0;
    pt[1] = o->markerSize - 4;
    pt[2] = 4;
    pt[3] = o->markerSize + 4;
    pt[4] = -4;
    pt[5] = o->markerSize + 4;
    for (i = 0; i < 3; i++) {
        x = q[i * 2];
        y = q[i * 2 + 1];
        q[i * 2] = o->projectedX + ((c * x - s * y) >> 14) + dx;
        q[i * 2 + 1] = o->projectedY + ((s * x + c * y) >> 14) + dy;
    }
    p = &((TargetHudPackets *)targetPacketBase)->linesF2[targetPacketLists[2]];
    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    p->x0 = pt[0];
    p->y0 = pt[1];
    p->x1 = pt[2];
    p->y1 = pt[3];
    targetPacketLists[2]++;
    p++;
    p->r0 = 0;
    p->g0 = 0xFF;
    p->b0 = 0;
    p->x0 = pt[0];
    p->y0 = pt[1];
    p->x1 = pt[4];
    p->y1 = pt[5];
    targetPacketLists[2]++;
    return 0;
}

void drawTargetIcon(s32 kind, s32 x, s32 y)
{
    HudTextureRect *t;
    TargetSpritePacket *p;
    TargetHudPackets *b;
    int *counts;
    u8 icon = kind;

    if (icon != 0) {
        t = &hudIconRects[icon];
        counts = targetPacketLists;
        b = (TargetHudPackets *)targetPacketBase;
        p = &b->labelAndIconSprites[counts[4]];
        p->x0 = x - t->width - 2;
        p->y0 = y;
        p->u0 = t->u;
        p->v0 = t->v;
        p->w = t->width;
        p->h = t->height;
        switch (icon) {
        case 1:
            p->r0 = 0x83;
            p->g0 = 0;
            p->b0 = 0;
            break;
        case 2:
            p->r0 = 0x83;
            p->g0 = 0x83;
            p->b0 = 0;
            break;
        case 3:
            p->r0 = 0;
            p->g0 = 0x23;
            p->b0 = 0x83;
            break;
        }
        targetPacketLists[4]++;
    }
}

void drawTargetLabel(s32 labelIndex, s32 x, s32 y)
{
    HudTextureRect *t = &hudLabelRects[labelIndex];
    TargetSpritePacket *p;

    if (t->width != 0) {
        p = &((TargetHudPackets *)targetPacketBase)->labelAndIconSprites[targetPacketLists[4]];
        p->r0 = 0;
        p->g0 = 0x83;
        p->b0 = 0;
        p->x0 = x - t->width - 2;
        p->y0 = y;
        p->u0 = t->u;
        p->v0 = t->v;
        p->w = t->width;
        p->h = t->height;
        targetPacketLists[4]++;
    }
}

#ifndef REGION_INTERNATIONAL
void drawSmallTargetLabel(s32 labelIndex, s32 x, s32 y)
{
    HudTextureRect *t = &hudSmallLabelRects[labelIndex];
    TargetSpritePacket *p;

    if (t->width != 0) {
        p = &((TargetHudPackets *)targetPacketBase)->labelAndIconSprites[targetPacketLists[4]];
        p->r0 = 0;
        p->g0 = 0x83;
        p->b0 = 0;
        p->x0 = x + 2;
        p->y0 = y;
        p->u0 = t->u;
        p->v0 = t->v;
        p->w = t->width;
        p->h = t->height;
        targetPacketLists[4]++;
    }
}
#endif

void resetLockReticle(void)
{
    reticle.x = 0xA0;
    reticle.y = RENDER_CENTER_Y;
    reticle.state = 0;
    reticle.slot = 0;
    reticle.size = 0x40;
}

s32 tryStartLockReticle(s32 targetSlot)
{
    if (reticle.state == 0) {
        reticle.state = 1;
        reticle.x = 0xA0;
        reticle.y = RENDER_CENTER_Y;
        reticle.slot = targetSlot;
        reticle.size = 2;
        return 1;
    } else {
        return 0;
    }
}

s32 cancelLockReticle(
#ifdef REGION_INTERNATIONAL
    void
#else
    s32 unused
#endif
)
{
    reticle.state = 0;
    return 0xFF;
}

/* PROTO: Japan returns zero on early exits and on lock. The caller ignores the result during pursuit. */
HudMarkerResult updateLockReticle(void)
{
    Reticle *r = &reticle;
    TargetMarkerSlot *target = targetMarkerSlots[r->slot];
    int dx, dy, ds;

    if (!target)
        return HUD_MARKER_STATUS(0);
    if (!reticle.state)
        return HUD_MARKER_STATUS(0);
    if (!target->markerState) {
#ifdef REGION_INTERNATIONAL
        cancelLockReticle();
#else
        cancelLockReticle(0);
#endif
        return HUD_MARKER_STATUS(0);
    }
    if (objectSlotFlags[r->slot] & 1) {
        if (!objectSlotState[r->slot])
            return HUD_MARKER_STATUS(0);
        if (!(objectSlotState[r->slot]->trackingFlags & 8)) {
            reticle.state = 0;
            return HUD_MARKER_STATUS(0);
        }
    } else {
        reticle.state = 0;
        return HUD_MARKER_STATUS(0);
    }
    if (reticle.state == 1 && !(stageScene->sceneTicks & 7))
        restartGameSample(0x2D);
    if (r->state == 2 && !(stageScene->sceneTicks & 7))
        restartGameSample(0x32);
    if (r->state == 2) {
        r->x = target->projectedX;
        r->y = target->projectedY;
        r->size = target->markerSize;
        return HUD_MARKER_STATUS(0);
    }
    dx = target->projectedX - r->x;
    dy = target->projectedY - r->y;
    ds = target->markerSize - r->size;
    if (dx == 0 && dy == 0 && ds == 0) {
        if (r->state != 2 && (CURRENT_MISSION == 4 || CURRENT_MISSION == 8 ||
                              CURRENT_MISSION == 15 || CURRENT_MISSION == 30) &&
            (sceneObjectSlots[r->slot]->flags & 0x100))
            selectDisplayMessage(14);
#ifndef REGION_INTERNATIONAL
        if (objectSlotFlags[r->slot] & 0x800000)
            requestPanelCue(8, 0, primaryObjectBindings[r->slot].kindParams->panelCueSelector);
#endif
        r->state = 2;
        return HUD_MARKER_STATUS(0);
    }
    if (dx > r->size)
        r->x += r->size;
    else if (dx < -r->size)
        r->x -= r->size;
    else
        r->x += dx;
    if (dy > r->size)
        r->y += r->size;
    else if (dy < -r->size)
        r->y -= r->size;
    else
        r->y += dy;
    if (ds > 4)
        r->size += 4;
    else if (ds < -4)
        r->size -= 4;
    else
        r->size += ds;
    dx = target->projectedX - r->x;
    dy = target->projectedY - r->y;
    ds = target->markerSize - r->size;
    if (dx == 0 && dy == 0 && ds == 0) {
        if (r->state != 2 && (CURRENT_MISSION == 4 || CURRENT_MISSION == 8 ||
                              CURRENT_MISSION == 15 || CURRENT_MISSION == 30) &&
            (sceneObjectSlots[r->slot]->flags & 0x100))
            selectDisplayMessage(14);
#ifndef REGION_INTERNATIONAL
        if (objectSlotFlags[r->slot] & 0x800000)
            requestPanelCue(8, 0, primaryObjectBindings[r->slot].kindParams->panelCueSelector);
#endif
        r->state = 2;
        return HUD_MARKER_STATUS(0);
    }
}

/* Queues the lock-on reticle around (reticle.x, reticle.y): a diamond of two
 * three-point lines while the kind is under 0x20, otherwise eight line
 * segments. Japan returns 0 when the reticle is off; retail sets no return value on
 * the drawing paths. */
HudMarkerResult drawLockReticle(void)
{
    s16 w;
    s32 x;
    s32 y;
    s32 s;
    s32 kind;

    if (reticle.state == 0) {
        return HUD_MARKER_STATUS(0);
    }
    w = reticle.size;
    x = reticle.x;
    y = reticle.y;
    kind = reticle.slot;
    s = w;
    if (kind < 0x20) {
        LINE_F3 *t;

        s += w >> 3;
        t = (LINE_F3 *)&((TargetHudPackets *)targetPacketBase)->linesF3[targetPacketLists[3]];
        t->r0 = 0xFF;
        t->g0 = 0;
        t->b0 = 0;
        t->x0 = x;
        t->y0 = y - s;
        t->x1 = x + s;
        t->y1 = y;
        t->x2 = x;
        t->y2 = y + s;
        targetPacketLists[3]++;
        t++;
        t->r0 = 0xFF;
        t->g0 = 0;
        t->b0 = 0;
        t->x0 = x;
        t->y0 = y - s;
        t->x1 = x - s;
        t->y1 = y;
        t->x2 = x;
        t->y2 = y + s;
        targetPacketLists[3]++;
    } else {
        LINE_F2 *p;
        s32 q = w >> 2;

        p = &((TargetHudPackets *)targetPacketBase)->linesF2[targetPacketLists[2]];
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x;
        p->y0 = y - s;
        p->y1 = y - q;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x;
        p->y0 = y + s;
        p->y1 = y + q;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x - s;
        p->x1 = x - q;
        p->y0 = p->y1 = y;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x + s;
        p->x1 = x + q;
        p->y0 = p->y1 = y;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x - q;
        p->x1 = x + q;
        p->y0 = p->y1 = y - s;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = x - q;
        p->x1 = x + q;
        p->y0 = p->y1 = y + s;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x - s;
        p->y0 = y - q;
        p->y1 = y + q;
        targetPacketLists[2]++;
        p++;
        p->r0 = 0xFF;
        p->g0 = 0;
        p->b0 = 0;
        p->x0 = p->x1 = x + s;
        p->y0 = y - q;
        p->y1 = y + q;
        targetPacketLists[2]++;
    }
}
