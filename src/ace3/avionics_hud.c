#include "ace3/model_draw.h"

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

void drawAvionicsHud(MissionHudFrame *hudFrame)
{
    s32 h;
    s32 idx;

    beginAvionicsHudPackets();
    if (hudFrame->activeCamera->mode & 0x401) {
        drawOrientationMarkerForLookOffset(hudFrame, 0);
        drawHorizonLines(0);
        h = func_800A70E8();
        projectSight(hudFrame, 0);
        drawPitchLadder(hudFrame, 0);
        SetGeomScreen(0x78);
        drawCompassRing(hudFrame, 0);
        SetGeomScreen(h);
        drawSightCorners(hudFrame, 0);
    }
    if (stageScene->sceneState & 4) {
        idx = sharedHudState.targetSlot;
        drawTargetDirectionPointer(hudFrame, 0);
        if (idx != 0xFF) {
            if (~sceneObjectSlots[idx]->flags & 0x40) {
                drawPredictedAimPoint();
            }
        }
        if (sharedHudState.showBallisticImpact == 1) {
            drawBallisticImpactMarker(hudFrame);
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

void drawOrientationMarkerForLookOffset(MissionHudFrame *hudFrame, s32 unused)
{
    unsigned short *p = (unsigned short *)hudFrame->lookAngles;

    if ((unsigned short)(p[0] + 2) < 5 &&
        (unsigned short)(p[1] + 2) < 5 &&
        (unsigned short)(p[2] + 2) < 5)
        return;

    drawPlayerOrientationMarker(hudFrame, 0);
}

s32 projectSight(MissionHudFrame *ctx, int unused)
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

void drawPlayerOrientationMarker(MissionHudFrame *ctx, s32 unused)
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

void drawHorizonLines(s32 unused)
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

s32 drawPitchLadder(MissionHudFrame *ctx, s32 unused)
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

s32 drawCompassLabel(MissionHudFrame *, s32);

s32 drawCompassRing(MissionHudFrame *ctx, s32 unused)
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

s32 drawCompassLabel(MissionHudFrame *ctx, s32 angle)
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

s32 drawTargetDirectionPointer(MissionHudFrame *hudFrame, s32 unused)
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

void drawSightCorners(MissionHudFrame *ctx, s32 unused)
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
    SceneObject *obj;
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
        StageCamera *view = stageScene->activeCamera;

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

void drawBallisticImpactMarker(MissionHudFrame *ctx)
{
    SVECTOR point;
    SVECTOR screen;
    MATRIX matrix;
    VECTOR offset;
    long depth, flag;
    SceneObject *player = sceneObjectSlots[0];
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
