#include "ace3/hud_render.h"

int *radarPacketLists;
int radarPacketBase;
RadarTransform *radarTransform;

u8 radarMapX[8] = { 96, 112, 208, 96, 208, 96, 208, 0 };
#ifdef REGION_EUR
u8 radarMapY[8] = { 80, 64, 80, 64, 64, 176, 176, 0 };
#else
u8 radarMapY[8] = { 72, 56, 72, 56, 56, 168, 168, 0 };
#endif
u8 radarMapW[8] = { 16, 96, 16, 16, 16, 16, 16, 0 };
u8 radarMapH[8] = { 96, 128, 96, 16, 16, 16, 16, 0 };
u8 radarCornerX[4] = { 96, 208, 96, 208 };
#ifdef REGION_EUR
u8 radarCornerY[4] = { 64, 64, 176, 176 };
#else
u8 radarCornerY[4] = { 56, 56, 168, 168 };
#endif
u16 radarLabelX[4] = { 154, 226, 82, 154 };
#ifdef REGION_EUR
u16 radarLabelY[4] = { 55, 124, 124, 194 };
#else
u16 radarLabelY[4] = { 47, 116, 116, 186 };
#endif
u8 radarLabelU[4] = { 124, 136, 148, 160 };
u16 radarWingAngles[2] = { 0xfd00, 0x300 };
u8 radarWingShifts[4] = { 10, 10, 0, 0 };

#define PKT ((RadarDrawPage *)radarPacketBase)

void initSmallRadarPackets(void);

#define setXY2(p, _x0, _y0, _x1, _y1) \
    ((p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1))
#define setXY3(p, _x0, _y0, _x1, _y1, _x2, _y2) \
    ((p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), (p)->x2 = (_x2), (p)->y2 = (_y2))

typedef struct { int buf[2]; int blipSpriteCount, mapMarkerTileCount, smallLineCount, smallPolylineCount, specialPointFlags; } RadarPacketLists;
void initRadarPackets(void)
{
    RECT r;
    s32 j;
    s32 i;
    SPRT *s;
    TILE *t;
    LINE_F2 *l2;
    LINE_F3 *l3;
    POLY_FT4 *p;
    POLY_F4 *f4;

    radarPacketLists = allocResidentBytes(0x1C);
    for (j = 0; j < 2; j++) {
        ((RadarPacketLists *)radarPacketLists)->buf[j] = radarPacketBase = (int)allocResidentBytes(0x1080);
        s = PKT->blipSprites;
        for (i = 0; i < 0x40; i++) {
            setSprt(s);
            s->clut = 0x7F98;
            setSemiTrans(s, 1);
            s++;
        }
        t = PKT->mapMarkerTiles;
        for (i = 0; i < 0x40; i++) {
            setTile(t);
            setSemiTrans(t, 1);
            t++;
        }
        l2 = PKT->smallLines;
        for (i = 0; i < 8; i++) {
            setLineF2(l2);
            setRGB0(l2, 0, 0x80, 0);
            setSemiTrans(l2, 1);
            l2++;
        }
        l3 = PKT->smallPolylines;
        for (i = 0; i < 8; i++) {
            setLineF3(l3);
            setRGB0(l3, 0, 0x80, 0);
            setSemiTrans(l3, 1);
            l3++;
        }
        r.x = 0xC;
        r.y = PANEL_TOP_Y;
        r.w = 0x40;
        r.h = 0x40;
        if (j == 1)
            r.y = 0x100 + PANEL_TOP_Y;
        SetDrawArea(&PKT->smallDrawAreas[0], &r);
        r.x = 0;
        r.y = 0;
        r.w = 0x140;
        r.h = RENDER_HEIGHT;
        if (j == 1)
            r.y += 0x100;
        SetDrawArea(&PKT->smallDrawAreas[1], &r);
        l2 = PKT->specialPointWingLines;
        for (i = 0; i < 2; i++) {
            setLineF2(l2);
            setSemiTrans(l2, 1);
            l2++;
        }
        for (i = 0; i < 3; i++) {
            setPolyF3(&PKT->specialPointTriangles[i]);
            setSemiTrans(&PKT->specialPointTriangles[i], 1);
        }
        p = PKT->mapQuads;
        for (i = 0; i < 7; i++) {
            setPolyFT4(p);
            setSemiTrans(p, 1);
            setRGB0(p, 0x83, 0x83, 0x83);
            p->tpage = 5;
            p->clut = 0x5714;
            setXYWH(p, radarMapX[i], radarMapY[i], radarMapW[i], radarMapH[i]);
            p++;
        }
        p = PKT->mapCornerQuads;
        t = PKT->mapCornerTiles;
        for (i = 0; i < 4; i++) {
            setPolyFT4(p);
            setSemiTrans(p, 1);
            setRGB0(p, 0x83, 0x83, 0x83);
            p->tpage = 0x36;
            p->clut = 0x7F99;
            setXYWH(p, radarCornerX[i], radarCornerY[i], 0x10, 0x10);
            setTile(t);
            setSemiTrans(t, 1);
            setRGB0(t, 0, 0, 0);
            t->x0 = radarCornerX[i];
            t->y0 = radarCornerY[i];
            t->w = 0x10;
            t->h = 0x10;
            p++;
            t++;
        }
        setUV4(&PKT->mapCornerQuads[0], 0x70, 0x37, 0x80, 0x37, 0x70, 0x47, 0x80, 0x47);
        setUV4(&PKT->mapCornerQuads[1], 0x7F, 0x37, 0x6F, 0x37, 0x7F, 0x47, 0x6F, 0x47);
        setUV4(&PKT->mapCornerQuads[2], 0x70, 0x46, 0x80, 0x46, 0x70, 0x36, 0x80, 0x36);
        setUV4(&PKT->mapCornerQuads[3], 0x7F, 0x46, 0x6F, 0x46, 0x7F, 0x36, 0x6F, 0x36);
        l3 = PKT->mapBracketLines;
        for (i = 0; i < 4; i++) {
            setLineF3(l3);
            setSemiTrans(l3, 1);
            setRGB0(l3, 0, 0xFF, 0);
            l3++;
        }
        setXY3(&PKT->mapBracketLines[0], 0x88, RENDER_CENTER_Y - 32, 0x80, RENDER_CENTER_Y - 32, 0x80, RENDER_CENTER_Y - 24);
        setXY3(&PKT->mapBracketLines[1], 0xB8, RENDER_CENTER_Y - 32, 0xC0, RENDER_CENTER_Y - 32, 0xC0, RENDER_CENTER_Y - 24);
        setXY3(&PKT->mapBracketLines[2], 0x88, RENDER_CENTER_Y + 32, 0x80, RENDER_CENTER_Y + 32, 0x80, RENDER_CENTER_Y + 24);
        setXY3(&PKT->mapBracketLines[3], 0xB8, RENDER_CENTER_Y + 32, 0xC0, RENDER_CENTER_Y + 32, 0xC0, RENDER_CENTER_Y + 24);
        l2 = PKT->mapTickLines;
        for (i = 0; i < 10; i++) {
            setLineF2(l2);
            setSemiTrans(l2, 1);
            setRGB0(l2, 0, 0xFF, 0);
            l2++;
        }
        setXY2(&PKT->mapTickLines[0], 0x9C, RENDER_CENTER_Y - 32, 0xA4, RENDER_CENTER_Y - 32);
        setXY2(&PKT->mapTickLines[1], 0x9C, RENDER_CENTER_Y, 0xA4, RENDER_CENTER_Y);
        setXY2(&PKT->mapTickLines[2], 0x9C, RENDER_CENTER_Y + 32, 0xA4, RENDER_CENTER_Y + 32);
        setXY2(&PKT->mapTickLines[3], 0x80, RENDER_CENTER_Y, 0x84, RENDER_CENTER_Y);
        setXY2(&PKT->mapTickLines[4], 0xBC, RENDER_CENTER_Y, 0xC0, RENDER_CENTER_Y);
        setXY2(&PKT->mapTickLines[5], 0x80, RENDER_CENTER_Y - 4, 0x80, RENDER_CENTER_Y + 4);
        setXY2(&PKT->mapTickLines[6], 0xA0, RENDER_CENTER_Y - 4, 0xA0, RENDER_CENTER_Y + 4);
        setXY2(&PKT->mapTickLines[7], 0xC0, RENDER_CENTER_Y - 4, 0xC0, RENDER_CENTER_Y + 4);
        setXY2(&PKT->mapTickLines[8], 0xA0, RENDER_CENTER_Y - 32, 0xA0, RENDER_CENTER_Y - 28);
        setXY2(&PKT->mapTickLines[9], 0xA0, RENDER_CENTER_Y + 32, 0xA0, RENDER_CENTER_Y + 28);
        f4 = PKT->mapHeadingQuads;
        for (i = 0; i < 2; i++) {
            setPolyF4(f4);
            setSemiTrans(f4, 1);
            setRGB0(f4, 0x10, 0x20, 0x10);
            f4++;
        }
        s = &PKT->mapPlayerSprite;
        setSprt(s);
        setSemiTrans(s, 1);
        setRGB0(s, 0x83, 0x83, 0x83);
        s->clut = 0x7F98;
        s->x0 = 0x9C;
        s->y0 = RENDER_CENTER_Y - 4;
        s->w = 8;
        s->h = 9;
        s = PKT->mapLabelSprites;
        for (i = 0; i < 4; i++) {
            setSprt(s);
            setSemiTrans(s, 1);
            setRGB0(s, 0, 0x83, 0);
            s->clut = 0x7F98;
            s->x0 = radarLabelX[i];
            s->y0 = radarLabelY[i];
            s->u0 = radarLabelU[i];
            s->v0 = 0x67;
            s->w = 0xC;
            s->h = 7;
            s++;
        }
        setlen(&PKT->mapTexturePages[0], 1);
        PKT->mapTexturePages[0].code[0] = 0xE1000205;
        setlen(&PKT->mapTexturePages[1], 1);
        PKT->mapTexturePages[1].code[0] = 0xE1000236;
        setlen(&PKT->mapTexturePages[2], 1);
        PKT->mapTexturePages[2].code[0] = 0xE1000236;
        setlen(&PKT->mapTexturePages[3], 1);
        PKT->mapTexturePages[3].code[0] = 0xE1000236;
        PKT->mapMaskModes[0].code[0] = 0xE6000000;
        PKT->mapMaskModes[0].code[1] = 0;
        PKT->mapMaskModes[1].code[0] = 0xE6000002;
        PKT->mapMaskModes[1].code[1] = 0;
        PKT->mapMaskModes[2].code[0] = 0xE6000000;
        PKT->mapMaskModes[2].code[1] = 0;
    }
    initSmallRadarPackets();
}

void initSmallRadarPackets(void)
{
    s32 j;
    s32 i;
    s32 k;
    POLY_FT4 *p;
    RadarDrawPage *b;
    int *r;
    SPRT *s;
    TILE *t;

    for (j = 0; j < 2; j++) {
        r = radarPacketLists + j;
        radarPacketBase = *r;
        p = &PKT->smallMapQuad;
        setPolyFT4(p);
        setSemiTrans(p, 1);
        p->r0 = 0x63;
            p->g0 = 0x63;
            p->b0 = 0x63;
        p->tpage = 5;
        p->clut = 0x5714;
        for (i = 0; i < 8; i++) {
            k = i & 3;
            p = &PKT->smallQuadrants[i];
            setPolyFT4(p);
            setSemiTrans(p, 1);
            p->tpage = 0x36;
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->clut = 0x7F99;
            p->x0 = hudQuadOrigins[k][0];
            p->y0 = hudQuadOrigins[k][1];
            p->x1 = hudQuadOrigins[k][0] + 0x20;
            p->y1 = hudQuadOrigins[k][1];
            p->x2 = hudQuadOrigins[k][0];
            p->y2 = hudQuadOrigins[k][1] + 0x20;
            p->x3 = hudQuadOrigins[k][0] + 0x20;
            p->y3 = hudQuadOrigins[k][1] + 0x20;
            p->u0 = hudQuadU[k][0];
            p->v0 = hudQuadV[k][0];
            p->u1 = hudQuadU[k][1];
            p->v1 = hudQuadV[k][1];
            p->u2 = hudQuadU[k][2];
            p->v2 = hudQuadV[k][2];
            p->u3 = hudQuadU[k][3];
            p->v3 = hudQuadV[k][3];
        }
        b = PKT;
        for (i = 0; i < 3; i++) {
            setaddr(&b->smallQuadrants[i], &b->smallQuadrants[i + 1]);
            setaddr(&b->smallQuadrants[i + 4], &b->smallQuadrants[i + 5]);
        }
        s = &PKT->smallOverlaySprites[0];
        s->clut = 0x7F18;
        s->v0 = 0x37;
        s->w = 0x50;
        s->h = 0x49;
        setSprt(s);
        s->u0 = 0;
        s->x0 = 6;
        setSemiTrans(s, 1);
        s->y0 = PANEL_TOP_Y - 2;
        s = &PKT->smallOverlaySprites[1];
        s->clut = 0x7F98;
        setSprt(s);
        s->v0 = 0x2D;
        s->u0 = 0;
        s->h = 0xA;
        s->x0 = 0xA;
        setSemiTrans(s, 1);
        s->w = 0xC;
        s->y0 = PANEL_TOP_Y - 2;
        setlen(&PKT->smallTexturePages[0], 1);
        PKT->smallTexturePages[0].code[0] = 0xE1000236;
        setlen(&PKT->smallTexturePages[1], 1);
        PKT->smallTexturePages[1].code[0] = 0xE1000236;
        for (i = 0; i < 2; i++) {
            t = &PKT->smallBlackTiles[i];
            setTile(t);
            setSemiTrans(t, 1);
            t->r0 = 0;
            t->g0 = 0;
            t->b0 = 0;
            t->x0 = hudQuadOrigins[0][0];
            t->y0 = hudQuadOrigins[0][1];
            t->w = 0x40;
            t->h = 0x40;
        }
        PKT->smallMaskModes[0].code[0] = 0xE6000000;
        PKT->smallMaskModes[0].code[1] = 0;
        PKT->smallMaskModes[1].code[0] = 0xE6000002;
        PKT->smallMaskModes[1].code[1] = 0;
        PKT->smallMaskModes[2].code[0] = 0xE6000000;
        PKT->smallMaskModes[2].code[1] = 0;
        PKT->smallMaskModes[3].code[0] = 0xE6000002;
        PKT->smallMaskModes[3].code[1] = 0;
        PKT->smallMaskModes[4].code[0] = 0xE6000000;
        PKT->smallMaskModes[4].code[1] = 0;
    }
}

void drawRadarHud(MissionHudFrame *hudFrame)
{
    beginRadarPackets();
    prepareRadarView(hudFrame);
    updateRadarDistances();
    updateRadarRange();
    prepareSmallRadarOverlay();
#ifdef REGION_INTERNATIONAL
    mapRadarQuad();
#else
    mapRadarQuad(hudFrame);
#endif
    projectRadarBlips();
    drawSmallRadarBlips();
    linkRadarPackets();
#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->radarMapDisabled == 0 && (gameDisplayState->input.held & 0x8000)) {
#else
    if (gameDisplayState->radarMapDisabled == 0 && (gameDisplayState->input.held & 0x8000)) {
#endif
        drawRadarMap();
        linkRadarMapPackets();
    }
}

void beginRadarPackets(void)
{
    int *p = radarPacketLists;
    GameDisplayState *q = gameDisplayState;
    int *r;
    int t;

    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    p[6] = 0;
    t = q->displayBufferIndex;
    r = p + t;
    radarPacketBase = *r;
}

#define HUD ((RadarPacketLists *)radarPacketLists)

/* Links a draw-mode packet (two words long) in front of an ordering-table entry. */
#define ADD_MODE(ot, p) (*(u_long *)(p) = *(ot) | 0x02000000, *(ot) = (u_long)(p) << 8 >> 8)

void linkRadarPackets(void)
{
    u_long *ot = (u_long *)stageScene->activeOrderingTable;
    LINE_F3 *l;
    s32 i;

    if (HUD->specialPointFlags & 2) {
        for (i = 0; i < 3; i++) {
            addPrim(ot, &PKT->specialPointTriangles[i]);
        }
    }
    for (i = 0; i < HUD->smallLineCount; i++) {
        addPrim(ot, &PKT->smallLines[i]);
    }
    addPrim(ot, &PKT->smallOverlaySprites[0]);
    addPrim(ot, &PKT->smallOverlaySprites[1]);
    addPrim(ot, &PKT->smallDrawAreas[1]);
    ADD_MODE(ot, &PKT->smallMaskModes[4]);
    if (HUD->specialPointFlags & 1) {
        for (i = 0; i < 2; i++) {
            addPrim(ot, &PKT->specialPointWingLines[i]);
        }
    }
    for (i = 0, l = PKT->smallPolylines; i < HUD->smallPolylineCount; i++, l++) {
        addPrim(ot, l);
    }
    for (i = 0; i < HUD->blipSpriteCount; i++) {
        addPrim(ot, &PKT->blipSprites[i]);
    }
    ADD_MODE(ot, &PKT->smallMaskModes[3]);
    addPrims(ot, &PKT->smallQuadrants[4], &PKT->smallQuadrants[7]);
    addPrim(ot, &PKT->smallBlackTiles[1]);
    ADD_MODE(ot, &PKT->smallMaskModes[2]);
    addPrim(ot, &PKT->smallTexturePages[0]);
    addPrim(ot, &PKT->smallMapQuad);
    ADD_MODE(ot, &PKT->smallMaskModes[1]);
    addPrims(ot, &PKT->smallQuadrants[0], &PKT->smallQuadrants[3]);
    addPrim(ot, &PKT->smallBlackTiles[0]);
    ADD_MODE(ot, &PKT->smallMaskModes[0]);
    addPrim(ot, &PKT->smallDrawAreas[0]);
    addPrim(ot, &PKT->smallTexturePages[1]);
}

void linkRadarMapPackets(void)
{
    u_long *ot = (u_long *)stageScene->activeOrderingTable;
    s32 i;

    if (stageScene->sceneTicks & 8) {
        addPrim(ot, &PKT->mapPlayerSprite);
    }
    addPrim(ot, &PKT->mapTexturePages[3]);
    for (i = 0; i < HUD->mapMarkerTileCount; i++) {
        addPrim(ot, &PKT->mapMarkerTiles[i]);
    }
    addPrim(ot, &PKT->mapTexturePages[2]);
    for (i = 0; i < 2; i++) {
        addPrim(ot, &PKT->mapHeadingQuads[i]);
    }
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapLabelSprites[i]);
    }
    addPrim(ot, &PKT->mapTexturePages[1]);
    for (i = 0; i < 10; i++) {
        addPrim(ot, &PKT->mapTickLines[i]);
    }
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapBracketLines[i]);
    }
    for (i = 0; i < 3; i++) {
        addPrim(ot, &PKT->mapQuads[i]);
    }
    ADD_MODE(ot, &PKT->mapMaskModes[2]);
    for (i = 3; i < 7; i++) {
        addPrim(ot, &PKT->mapQuads[i]);
    }
    ADD_MODE(ot, &PKT->mapMaskModes[1]);
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapCornerQuads[i]);
    }
    for (i = 0; i < 4; i++) {
        addPrim(ot, &PKT->mapCornerTiles[i]);
    }
    ADD_MODE(ot, &PKT->mapMaskModes[0]);
}

void prepareRadarView(MissionHudFrame *hudFrame)
{
    RadarTransform *out;
    s32 *p;
    u16 *q;

    p = (s32 *)hudFrame->position;
    out = (RadarTransform *)0x1F800100;
    out->worldX = p[0] >> 12;

    p = (s32 *)hudFrame->position;
    out->worldZ = p[2] >> 12;

    q = (u16 *)hudFrame->angles;
    out->sinHeading = ((s16)angleSinTable[q[1] & 0x3FFF]) >> 2;

    q = (u16 *)hudFrame->angles;
    out->cosHeading = ((s16)angleSinTable[(q[1] & 0x3FFF) + 0x1000]) >> 2;

    q = (u16 *)hudFrame->angles;
    out->heading = *(s16 *)(q + 1);
    radarTransform = out;
}

void updateRadarDistances(void)
{
    s32 i = 2;
    s32 dx;
    s32 dz;
    s32 m = -1; /* FAKE(var): -1 held in a saved register for the whole loop; the store is written twice to the same end */
    SceneObject *e;
    RadarBlip *p;

    for (; i < 0x40; i++) {
        p = &radarBlips[i];
        e = sceneObjectSlots[i];
        if (!(objectSlotFlags[i] & 0x2000)) {
            p->dist = m;
        } else if (e->flags & 0x40) {
            p->dist = m;
        } else {
            dx = (e->position.vx >> 12) - radarTransform->worldX;
            dz = radarTransform->worldZ - (e->position.vz >> 12);
            if (((dx < 0) ? -dx : dx) < 0x4000 && ((dz < 0) ? -dz : dz) < 0x4000) {
                p->dist = SquareRoot0(dx * dx + dz * dz);
            } else {
                dx >>= 4;
                dz >>= 4;
                p->dist = SquareRoot0(dx * dx + dz * dz) << 4;
            }
        }
    }
}

void updateRadarRange(void)
{
    s32 id = sharedHudState.targetSlot;
    s32 dist = 0x40000;
    s32 i;
    s32 d;

    if (gameDisplayState->input.held & 0x8000) {
        if (id != 0xFF && (objectSlotFlags[id] & 0x100) && radarBlips[id].dist != -1) {
            dist = radarBlips[id].dist;
        } else {
            for (i = 2; i < 0x40; i++) {
                if (!(~objectSlotFlags[i] & 0x100) && radarBlips[i].dist != -1 && radarBlips[i].dist < dist)
                    dist = radarBlips[i].dist;
            }
        }
        dist += dist >> 2;
    } else {
        if (id != 0xFF) {
            if (radarBlips[id].dist != -1)
                dist = radarBlips[id].dist;
        } else {
            for (i = 2; i < 0x20; i++) {
                if (radarBlips[i].dist != -1 && radarBlips[i].dist < dist)
                    dist = radarBlips[i].dist;
            }
        }
        if (dist < 0x3000)
            dist = 0x4000;
        else if (dist < 0x6000)
            dist = 0x8000;
        else
            dist = 0x10000;
    }
    d = sharedHudState.radarRange;
    dist = (d + dist) >> 1;
    if (dist & 1) {
        if (d < dist)
            dist++;
        else
            dist--;
    }
    if (dist < 0x2000)
        dist = 0x2000;
    if (dist > 0x40000)
        dist = 0x40000;
    sharedHudState.radarRange = dist;
}

void prepareSmallRadarOverlay(void)
{
    RadarDrawPage *base = PKT;
    LINE_F2 *q = &base->smallLines[radarPacketLists[4]];
    SharedHudState *p = &sharedHudState;
    SPRT *r;
    s32 v;

    q->r0 = p->brightRed >> 1;
    q->g0 = p->brightGreen >> 1;
    q->b0 = p->brightBlue >> 1;
    q->x0 = 0;
    q->y0 = RADAR_CENTER_Y - 1;
    q->x1 = 5;
    q->y1 = RADAR_CENTER_Y - 1;
    radarPacketLists[4]++;
    q++;
    q->r0 = p->brightRed >> 1;
    q->g0 = p->brightGreen >> 1;
    q->b0 = p->brightBlue >> 1;
    q->x0 = 0x56;
    q->y0 = PANEL_TOP_Y;
    q->x1 = 0x140;
    q->y1 = PANEL_TOP_Y;
    radarPacketLists[4]++;
    r = &PKT->smallOverlaySprites[0];
    r->r0 = p->dimRed;
    r->g0 = p->dimGreen;
    r->b0 = p->dimBlue;
    r = &PKT->smallOverlaySprites[1];
    r->r0 = p->dimRed >> 1;
    r->g0 = p->dimGreen >> 1;
    r->b0 = p->dimBlue >> 1;
    v = p->radarRange;
    if (v < 0x4001) {
        r->u0 = 0x18;
    } else if (v <= 0x8000) {
        /* FAKE(asm): keep the 0xC load out of the branch delay slot on PSX. */
        __asm__ volatile("" : : : "memory");
        r->u0 = 0xC;
    } else {
        r->u0 = 0;
    }
}

void mapRadarQuad(
#ifdef REGION_INTERNATIONAL
    void
#else
    MissionHudFrame *hudFrame
#endif
)
{
    s32 range = sharedHudState.radarRange;
    s32 left, right, top, bottom;
    s32 x0, y0, x1, y1, x2, y2, x3, y3;
    POLY_FT4 *p;

    left = ((radarTransform->worldX - range) >> 12) << 12;
    right = (((radarTransform->worldX + range) >> 12) << 12) + 0x1000;
    top = (((radarTransform->worldZ + range) >> 12) << 12) + 0x1000;
    bottom = ((radarTransform->worldZ - range) >> 12) << 12;
    if (left > 0x3FFFF) left = 0x3FFFF;
    if (left < -0x40000) left = -0x40000;
    if (right > 0x3FFFF) right = 0x3FFFF;
    if (right < -0x40000) right = -0x40000;
    if (top > 0x40000) top = 0x40000;
    if (top <= -0x40000) top = -0x3FFFF;
    if (bottom > 0x40000) bottom = 0x40000;
    if (bottom <= -0x40000) bottom = -0x3FFFF;

    left -= radarTransform->worldX;
    right -= radarTransform->worldX;
    top = radarTransform->worldZ - top;
    bottom = radarTransform->worldZ - bottom;
    x0 = (((left * radarTransform->cosHeading + top * radarTransform->sinHeading) >> 12) << 5) / range;
    y0 = (((-left * radarTransform->sinHeading + top * radarTransform->cosHeading) >> 12) << 5) / range;
    x1 = (((right * radarTransform->cosHeading + top * radarTransform->sinHeading) >> 12) << 5) / range;
    y1 = (((-right * radarTransform->sinHeading + top * radarTransform->cosHeading) >> 12) << 5) / range;
    x2 = (((left * radarTransform->cosHeading + bottom * radarTransform->sinHeading) >> 12) << 5) / range;
    y2 = (((-left * radarTransform->sinHeading + bottom * radarTransform->cosHeading) >> 12) << 5) / range;
    x3 = (((right * radarTransform->cosHeading + bottom * radarTransform->sinHeading) >> 12) << 5) / range;
    y3 = (((-right * radarTransform->sinHeading + bottom * radarTransform->cosHeading) >> 12) << 5) / range;

    p = &PKT->smallMapQuad;
    p->x0 = x0 + 44;
    p->y0 = y0 + RADAR_CENTER_Y;
    p->x1 = x1 + 44;
    p->y1 = y1 + RADAR_CENTER_Y;
    p->x2 = x2 + 44;
    p->y2 = y2 + RADAR_CENTER_Y;
    p->x3 = x3 + 44;
    p->y3 = y3 + RADAR_CENTER_Y;
    p->u0 = p->u2 = ((left + radarTransform->worldX) >> 12) + 64;
    p->u1 = p->u3 = ((right + radarTransform->worldX) >> 12) + 64;
    p->v0 = p->v1 = ((top - radarTransform->worldZ) >> 12) + 64;
    p->v2 = p->v3 = ((bottom - radarTransform->worldZ) >> 12) + 64;
}

void projectRadarBlips(void)
{
    projectObjectRadarBlips();
    if (sharedHudState.radarRange <= 0x8000)
        projectWeaponRadarBlips();
}

void projectObjectRadarBlips(void)
{
    s32 i;
    s32 range = sharedHudState.radarRange;
    SceneObject *self = sceneObjectSlots[0];
    s32 wide = range > 0x7FFF;

    for (i = 2; i < 0x40; i++) {
        RadarBlip *p = &radarBlips[i];
        SceneObject *e = sceneObjectSlots[i];
        s32 dx, dz;
        s32 x, y;
        s32 d;

        p->flags &= 0xF0;
        if (~e->flags & 0x4000) {
            continue;
        }
        if (~objectSlotFlags[i] & 1) {
            continue;
        }
        if (!(objectSlotFlags[i] & 0x2000)) {
            continue;
        }
        if (range < p->dist) {
            continue;
        }
        dx = (e->position.vx >> 12) - radarTransform->worldX;
        dz = radarTransform->worldZ - (e->position.vz >> 12);
        x = (((dx * radarTransform->cosHeading + dz * radarTransform->sinHeading) >> 12) << 5) / range;
        y = (((-dx * radarTransform->sinHeading + dz * radarTransform->cosHeading) >> 12) << 5) / range;
        if ((u32)(x + 0x1F) < 0x3F) {
            if ((u32)(y + 0x1F) < 0x3F) {
                u8 f;

                /* FAKE(var): dx and dz are reused for the screen position */
                dx = x + 0x2C;
                dz = y + RADAR_CENTER_Y;
                p->x = dx;
                p->y = dz;
                f = p->flags;
                p->flags = f | 1;
                if (wide) {
                    p->flags = f | 9;
                }
                if (sharedHudState.targetSlot == i) {
                    p->flags |= 4;
                }
                d = (-e->position.vy + self->position.vy) >> 12; /* FAKE(expr): the other height is read first */
                if (d > 0x1000) {
                    p->level = 2;
                } else if (d < -0x1000) {
                    p->level = 0;
                } else {
                    p->level = 1;
                }
                p->heading = ((e->rotation.vy - self->rotation.vy + 0x200) & 0x3FFF) >> 10;
                if (p->flags & 0x10) {
                    ObjectSlotState *o = objectSlotState[i];

                    if (o != 0) {
                        s32 v;

                        if (!(o->trackingFlags & 2) && !(o->projectionFlags & 0x20000)) {
                            v = 0x83 - ((o->playerDistance - 0x8000) >> 6);
                            if (v > 0x83) {
                                v = 0x83;
                            }
                            if (v < 0x13) {
                                v = 0x13;
                            }
                        } else {
                            v = 0x83;
                        }
                        p->lock = v;
                    }
                }
            }
        }
    }
}

void projectWeaponRadarBlips(void)
{
    s32 range = sharedHudState.radarRange;
    s32 i = 0;
    u32 dx;
    ParticlePools *objects;
    u32 flags;
    u32 bit;
    u32 dz;
    s32 x;
    s32 y;
    WeaponProjectile *e;
    RadarBlip *q;

    for (; i < 0x20; i++) {
        q = &particleRadarBlips[i];
        q->flags = 0;
        objects = particlePools;
        flags = ~objects->weaponProjectileMask;
        bit = 1u << i;
        if ((flags & bit) == 0) {
            u32 rotatedX, rotatedZ;

            /* FAKE(asm): keep the inactive path's branch delay slot empty. */
            __asm__ volatile("" : : : "memory");
            e = &objects->weaponProjectiles[i];
            dx = (u32)(e->positionX >> 12) - radarTransform->worldX;
            dz = (u32)radarTransform->worldZ - (e->positionZ >> 12);
            /* Keep the low word of each dot product before the signed shift. */
            rotatedX = dx * radarTransform->cosHeading + dz * radarTransform->sinHeading;
            x = (s32)((u32)((s32)rotatedX >> 12) << 5) / range;
            rotatedZ = -dx * radarTransform->sinHeading + dz * radarTransform->cosHeading;
            y = (s32)((u32)((s32)rotatedZ >> 12) << 5) / range;
            if ((u32)(x + 0x1F) < 0x3F && (u32)(y + 0x1F) < 0x3F) {
                dx = x + 0x2C;
                dz = y + RADAR_CENTER_Y;
                q->x = dx;
                q->y = dz;
                q->style = 2;
                q->color = 0;
                q->flags = q->flags | 1;
            }
        }
    }
}

/* Mission slots 0x12 and 0x25 copy this position when sceneArgument is 1. */
const RadarPoint specialRadarPoint = { -0x4C00000, -0x600000, -0x5B00000, {0} };

s32 emitRadarBlip(RadarBlip *blip);
s32 drawSpecialRadarPoint(RadarPoint *pose);

void drawSmallRadarBlips(void)
{
    s32 i;
    RadarPoint tbl;

    for (i = 2; i < 0x40; i++) {
        if (!(~objectSlotFlags[i] & 0x2000) && radarBlips[i].color == 0)
            emitRadarBlip(&radarBlips[i]);
    }
    for (i = 2; i < 0x40; i++) {
        if (!(~objectSlotFlags[i] & 0x2000) && radarBlips[i].color != 0)
            emitRadarBlip(&radarBlips[i]);
    }
    if (sharedHudState.radarRange <= 0x8000) {
        for (i = 0; i < 0x20; i++)
            emitRadarBlip(&particleRadarBlips[i]);
    }
    if ((CURRENT_MISSION == 0x12 || CURRENT_MISSION == 0x25) && stageScene->sceneArgument == 1) {
        /* FAKE(asm): keep address setup for the copy after the scene check. */
        __asm__ volatile("" : : : "memory");
        tbl = specialRadarPoint;
        drawSpecialRadarPoint(&tbl);
    }
}

s32 emitRadarBlip(RadarBlip *blip)
{
    SPRT *o;
    u32 brightness;
    s16 size;

    if (~blip->flags & 1)
        return 0;
    o = &PKT->blipSprites[radarPacketLists[2]];
    o->clut = 0x7F98;
    if (blip->flags & 8) {
        o->u0 = 0x62;
        o->v0 = 6;
        if (blip->color == 1) {
            o->w = 3;
            o->h = 3;
        } else {
            o->w = 2;
            o->h = 2;
        }
    } else if (blip->style == 0) {
        if (blip->level == 0) {
            o->u0 = blip->heading * 4 + 0x3E;
            o->v0 = 0x33;
            o->w = 4;
            o->h = 4;
        } else if (blip->level == 1) {
            o->u0 = blip->heading * 6;
            o->v0 = 0xB;
            o->w = 6;
            o->h = 6;
        } else if (blip->level == 2) {
            o->u0 = blip->heading << 3;
            o->v0 = 0x11;
            o->w = 8;
            o->h = 8;
        }
    } else if (blip->style == 1) {
        size = blip->level + 2;
        o->u0 = 0x62;
        o->v0 = 6;
        o->w = size;
        o->h = size;
    } else if (blip->style == 2) {
        o->u0 = 0x62;
        o->v0 = 6;
        o->w = 1;
        o->h = 1;
    }
    brightness = 0x83;
    if (blip->flags & 0x10)
        brightness = blip->lock;
    if (blip->flags & 4) {
        if (stageScene->sceneTicks & 2)
            brightness >>= 3;
    }
    switch (blip->color) {
    case 0:
        o->r0 = brightness >> 1;
        o->g0 = brightness >> 1;
        o->b0 = brightness >> 1;
        break;
    case 1:
        o->r0 = brightness;
        o->g0 = 0;
        o->b0 = 0;
        break;
    case 2:
        o->r0 = 0;
        o->g0 = 0;
        o->b0 = brightness;
        break;
    case 3:
        o->r0 = brightness;
        o->g0 = brightness;
        o->b0 = 0;
        break;
    }
    o->x0 = blip->x - (o->w >> 1);
    o->y0 = blip->y - (o->h >> 1);
    radarPacketLists[2]++;
    return 0;
}

s32 drawSpecialRadarPoint(RadarPoint *pose)
{
    MATRIX m;
    SVECTOR v;
    DVECTOR xy;
    long p, flag;
    s32 dx, dz, x, y, distance, i, range;
    s32 a, b;
    s32 j;
    u16 angle;
    s32 size, cameraDistance;
    LINE_F2 *line;
    POLY_F3 *tri;

    dx = (pose->x >> 12) - radarTransform->worldX;
    dz = radarTransform->worldZ - (pose->z >> 12);
    if (abs(dx) < 0x4000 && abs(dz) < 0x4000) {
        a = dx * dx + dz * dz;
        distance = SquareRoot0(a);
    } else {
        a = dx >> 4;
        b = dz >> 4;
        a = a * a + b * b;
        distance = SquareRoot0(a) << 4;
    }
    range = sharedHudState.radarRange;
    if (range < distance)
        return 0;
    x = (dx * radarTransform->cosHeading + dz * radarTransform->sinHeading) >> 12;
    y = (-dx * radarTransform->sinHeading + dz * radarTransform->cosHeading) >> 12;
    dx = (x * 32) / range;
    dz = (y * 32) / range;
    if ((u32)(dx + 31) >= 63 || (u32)(dz + 31) >= 63)
        return 0;

    dx += 44;
    dz += RADAR_CENTER_Y;
    for (i = 0; i < 2; i++) {
        s32 sine, cosine;

        angle = (radarWingAngles[i] + ((u16)radarTransform->heading - pose->tail[3])) & 0x3FFF;
        sine = angleSinTable[angle] >> radarWingShifts[i];
        cosine = angleSinTable[angle + 0x1000] >> radarWingShifts[i];
        line = &PKT->specialPointWingLines[i];
        a = dx + sine;
        b = dz + cosine;
        setRGB0(line, 255, 0, 0);
        setXY2(line, dx, dz, a, b);
    }
    HUD->specialPointFlags = 1;

    cameraDistance = worldDistance(pose, &stageScene->activeCamera->positionX);
    if (cameraDistance > 0x7FFF)
        return 0;
    v.vx = (pose->x - stageScene->activeCamera->positionX) >> 12;
    v.vy = (pose->y - stageScene->activeCamera->positionY) >> 12;
    v.vz = (pose->z - stageScene->activeCamera->positionZ) >> 12;
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix(&stageScene->viewMatrix);
    SetTransMatrix(&m);
    RotTransPers(&v, (int *)&xy, &p, &flag);
    if (flag < 0)
        return 0;

    size = (0x8000 - cameraDistance) >> 10;
    if (size > 8)
        size = 8;
    if (size < 2)
        size = 2;
    for (tri = PKT->specialPointTriangles, j = 0; j < 3; j++, tri++) {
        tri->r0 = (j + ((stageScene->sceneTicks >> 2) & 3)) << 6;
        tri->g0 = tri->r0 >> 1;
        tri->b0 = 0;
        tri->x0 = xy.vx;
        tri->y0 = xy.vy - (j * 2 + 1) * size;
        tri->x1 = xy.vx + size;
        tri->x2 = xy.vx - size;
        tri->y1 = tri->y2 = xy.vy - (j * 2 + 2) * size;
    }
    HUD->specialPointFlags |= 2;
    return 0;
}

int projectRadarPoint(void *st, short *out, unsigned short *in);

u8 radarMapU[8] = { 0, 8, 56, 0, 56, 0, 56, 0 };
u8 radarMapV[8] = { 8, 0, 8, 0, 0, 56, 56, 0 };
u8 radarMapWidth[8] = { 8, 48, 8, 8, 8, 8, 8, 0 };
u8 radarMapHeight[8] = { 48, 64, 48, 8, 8, 8, 8, 0 };

#define RADAR_SIN(a) ((s16)angleSinTable[(a) & 0x3FFF] >> 10)
#define RADAR_COS(a) ((s16)angleSinTable[((a) & 0x3FFF) + 0x1000] >> 10)

void drawRadarMap(void)
{
    s16 out[2];
    s16 in[2];
    SceneObject *o;
    TILE *t;
    s32 i;
    s32 x, z;
    s16 cx, cy;
    POLY_FT4 *q;
    POLY_F4 *f;
    s32 ang;
    s16 ox, oy;

    o = sceneObjectSlots[0];
    x = (o->position.vx >> 23) + 0x80;
    z = (-o->position.vz >> 23) + 0x80;
    if (x >= 0x100) {
        x = 0xFF;
    }
    if (x < 0) {
        x = 0;
    }
    if (z >= 0x100) {
        z = 0xFF;
    }
    if (z < 0) {
        z = 0;
    }
    if (x < 0x40) {
        in[0] = 0;
    } else if (x > 0xC0) {
        in[0] = 0x80;
    } else {
        in[0] = x - 0x40;
    }
    if (z < 0x40) {
        in[1] = 0;
    } else if (z > 0xC0) {
        in[1] = 0x80;
    } else {
        in[1] = z - 0x40;
    }
    ox = in[0] / 2;
    oy = in[1] / 2;
    for (i = 0, q = PKT->mapQuads; i < 7; i++, q++) {
        q->u0 = radarMapU[i] + ox;
        q->v0 = radarMapV[i] + oy;
        q->u1 = radarMapU[i] + ox + radarMapWidth[i];
        q->v1 = radarMapV[i] + oy;
        q->u2 = radarMapU[i] + ox;
        q->v2 = radarMapV[i] + oy + radarMapHeight[i];
        q->u3 = radarMapU[i] + ox + radarMapWidth[i];
        q->v3 = radarMapV[i] + oy + radarMapHeight[i];
    }
    {
        SPRT *s = &PKT->mapPlayerSprite;
        s32 frame;

        projectRadarPoint(&o->position, out, (u16 *)in);
        cx = out[0] + 0x60;
        cy = out[1] + RENDER_CENTER_Y - 64;
        s->x0 = cx - 4;
        s->y0 = cy - 4;
        frame = (((u32)(0x4200 - (o->rotation.vy & 0x3FFF)) >> 7) & 0x78) - 0x80;
        s->u0 = frame;
        s->v0 = 0x3B;
        ang = (0x1AAC - o->rotation.vy) & 0x3FFF;
    }
    for (i = 0, f = PKT->mapHeadingQuads; i < 2; i++, f++) {
        s32 s0, c0, s1, c1, s2, c2;

        s0 = RADAR_SIN(ang);
        c0 = RADAR_COS(ang);
        ang = (ang + 0x2AA) & 0x3FFF;
        s1 = RADAR_SIN(ang);
        c1 = RADAR_COS(ang);
        ang = (ang + 0x2AA) & 0x3FFF;
        f->x0 = cx + s0;
        f->y0 = cy + c0;
        f->x1 = cx;
        f->y1 = cy;
        f->x2 = cx + s1;
        f->y2 = cy + c1;
        s2 = RADAR_SIN(ang);
        c2 = RADAR_COS(ang);
        f->x3 = cx + s2;
        f->y3 = cy + c2;
    }
    /* Emit flagged targets before the translucent side markers. */
    t = &PKT->mapMarkerTiles[HUD->mapMarkerTileCount];
    for (i = 2; i < 0x40; i++) {
        o = sceneObjectSlots[i];
        if (~objectSlotFlags[i] & 0x100) {
            continue;
        }
        if (~o->flags & 0x4000) {
            continue;
        }
        if (~objectSlotFlags[i] & 1) {
            continue;
        }
        if (~objectSlotFlags[i] & 0x2000) {
            continue;
        }
        if (projectRadarPoint(&o->position, out, (u16 *)in) < 0) {
            continue;
        }
        t->x0 = out[0] + 0x60;
        t->y0 = out[1] + RENDER_CENTER_Y - 64;
        t->r0 = 0xFF;
        t->g0 = 0x40;
        t->b0 = 0x40;
        t->w = 2;
        t->h = 2;
        t->code &= ~2;
        t->x0--;
        t->y0--;
        HUD->mapMarkerTileCount++;
        t++;
    }
    for (i = 2; i < 0x40; i++) {
        o = sceneObjectSlots[i];
        if (objectSlotFlags[i] & 0x100) {
            continue;
        }
        if (~o->flags & 0x4000) {
            continue;
        }
        if (~objectSlotFlags[i] & 1) {
            continue;
        }
        if (~objectSlotFlags[i] & 0x2000) {
            continue;
        }
        if (projectRadarPoint(&o->position, out, (u16 *)in) < 0) {
            continue;
        }
        t->x0 = out[0] + 0x60;
        t->y0 = out[1] + RENDER_CENTER_Y - 64;
        if (o->flags & 0x40) {
            t->r0 = 0;
            t->g0 = 0;
            t->b0 = 0xFF;
            t->w = 2;
            t->h = 2;
        } else if (o->flags & 0x100) {
            t->r0 = 0xFF;
            t->g0 = 0xFF;
            t->b0 = 0;
            t->w = 2;
            t->h = 2;
        } else {
            t->r0 = 0x40;
            t->g0 = 0x40;
            t->b0 = 0x40;
            t->w = 2;
            t->h = 2;
        }
        t->code |= 2;
        HUD->mapMarkerTileCount++;
        t++;
    }
}

#undef RADAR_SIN
#undef RADAR_COS

int projectRadarPoint(void *st, short *out, unsigned short *in)
{
    int r1, r2, s, d;

    r1 = (*(int *)st >> 23) + 0x80;
    r2 = (-((int *)st)[2] >> 23) + 0x80;
    if (r1 >= 0x100) r1 = 0xFF;
    if (r1 < 0) r1 = 0;
    if (r2 >= 0x100) r2 = 0xFF;
    if (r2 < 0) r2 = 0;
    out[0] = r1 - in[0];
    out[1] = r2 - in[1];
    s = out[0];
    if (s < 0) return -1;
    d = out[1];
    if (d < 0) return -1;
    if (s >= 0x80) return -1;
    if (d >= 0x80) return -1;
    return 0;
}
