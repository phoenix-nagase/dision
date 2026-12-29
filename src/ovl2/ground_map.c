#include "ovl2/menu_effects.h"

#define MAP_VIEW ((GroundView *)groundView)

void allocateGroundView(short mode)
{
    groundView = (char *)allocResidentBytes(sizeof(GroundView));
    MAP_VIEW->seconds = -1;
}

void resetGroundViewMotion(void)
{
    short *p = (short *)groundView;

    p[0x48] = 0x80;
    p[0x49] = 0x80;
    ((GroundView *)p)->targetSpeed = 0;
    ((GroundView *)p)->targetTicks = 0;
    p[0x3E] = 0;
    p[0x3F] = 0;
    p[0x40] = 0;
}

void halveGroundMatrixRowsXZ(MATRIX *m)
{
    m->m[0][0] >>= 1;
    m->m[0][1] >>= 1;
    m->m[0][2] >>= 1;
    m->m[2][0] >>= 1;
    m->m[2][1] >>= 1;
    m->m[2][2] >>= 1;
}

void updateGroundViewCamera(void)
{
    VECTOR neg;
    VECTOR out;
    SVECTOR sv;
    MATRIX m;
    int flag;
    int dx, dy, dz;
    int n, x, bx, by;

    SetGeomOffset(OVL2_GS->records[0][5].offsetX + 0x9A, (short)OVL2_GS->records[0][5].offsetY + 0x9A);
    if (MAP_VIEW->phase == 0 && menuGraphics[0x14] >= 0x52) {
        if (menuGraphics[0x14] < 0x72) {
            MAP_VIEW->orbitAngles.vx = 0x400 - (menuGraphics[0x14] - 0x52) * 16;
            MAP_VIEW->orbitAngles.vy = menuGraphics[0x14] * 8 + 0x570;
            MAP_VIEW->orbitAngles.vz = 0;
            MAP_VIEW->orbitDistance = 0x8000 - (menuGraphics[0x14] - 0x52) * (0x8000 - 0x125C) / 32;
            x = MAP_VIEW->targetX / 256 * (n = 0x72 - menuGraphics[0x14]) / 32; /* FAKE(expr): n is taken after the division by 256 */
            by = (short)OVL2_GS->records[0][5].offsetY;
            bx = OVL2_GS->records[0][5].offsetX + 0x9A;
            x += bx;
            by += 0x9A;
            SetGeomOffset(x, by - (MAP_VIEW->targetZ / 256 * n / 32) * 2);
        } else {
            goto far; /* FAKE(goto): two separate range tests share one else block */
        }
    } else {
    far:
        MAP_VIEW->orbitAngles.vx = 0x200;
        MAP_VIEW->orbitAngles.vy = 0x900;
        MAP_VIEW->orbitAngles.vz = 0;
        MAP_VIEW->orbitDistance = 0x125C;
        SetGeomOffset(OVL2_GS->records[0][5].offsetX + 0x9A, (short)OVL2_GS->records[0][5].offsetY + 0x9A);
    }
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = MAP_VIEW->orbitDistance;
    RotMatrixYXZ(&MAP_VIEW->orbitAngles, &m);
    func_800A6ED8(&m, (VECTOR *)&MAP_VIEW->targetX);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0tr();
    gte_stlvnl(&MAP_VIEW->eye);
    gte_stflg(&flag);
    dx = MAP_VIEW->targetX - MAP_VIEW->eye.vx;
    dz = MAP_VIEW->targetZ - MAP_VIEW->eye.vz;
    dy = MAP_VIEW->targetY - MAP_VIEW->eye.vy;
    MAP_VIEW->viewAngles.vx = -ratan2(dy, SquareRoot0(dx * dx + dz * dz));
    MAP_VIEW->viewAngles.vy = ratan2(dx, dz);
    MAP_VIEW->viewAngles.vz = 0;
    RotMatrixYXZ(&MAP_VIEW->viewAngles, &MAP_VIEW->cameraMatrix);
    neg.vx = -MAP_VIEW->eye.vx;
    neg.vy = -MAP_VIEW->eye.vy;
    neg.vz = -MAP_VIEW->eye.vz;
    func_800A6ED8(&MAP_VIEW->cameraMatrix, &neg);
    MAP_VIEW->viewMatrix = MAP_VIEW->cameraMatrix;
    TransposeMatrix(&MAP_VIEW->cameraMatrix, &MAP_VIEW->viewMatrix);
    halveGroundMatrixRowsXZ(&MAP_VIEW->viewMatrix);
    ApplyMatrixLV(&MAP_VIEW->viewMatrix, &neg, &out);
    func_800A6ED8(&MAP_VIEW->viewMatrix, &out);
}

void initGroundShadeColors(void)
{
    *(int *)((char *)groundView + 0x894) = 0x804040;
    *(int *)((char *)groundView + 0x898) = 0x606040;
    *(int *)((char *)groundView + 0x89C) = 0x608040;
    *(int *)((char *)groundView + 0x8A0) = 0x408040;
    *(int *)((char *)groundView + 0x8A4) = 0x408060;
    *(int *)((char *)groundView + 0x8A8) = 0x408080;
    *(int *)((char *)groundView + 0x8AC) = 0x406080;
    *(int *)((char *)groundView + 0x8B0) = 0x404080;
    *(int *)((char *)groundView + 0x8B4) = 0x404060;
    *(int *)((char *)groundView + 0x8B8) = 0x849494;
    *(int *)((char *)groundView + 0x8BC) = 0x90A0A0;
    *(int *)((char *)groundView + 0x8C0) = 0xACB4B4;
    *(int *)((char *)groundView + 0x8C4) = 0xB4C4C4;
    *(int *)((char *)groundView + 0x8C8) = 0xC8D2D2;
    *(int *)((char *)groundView + 0x8CC) = 0xD2DCDC;
    *(int *)((char *)groundView + 0x8D0) = 0xE6F0F0;
}

void groundCommandNoOp(void) {
}

void placeGroundMarker(int arg)
{
    GroundMarker *e;
    unsigned char k;
    short t;
    int i;
    char *b;
    int o;

    k = MAP_VIEW->groundCommand->slot;
    e = MAP_VIEW->markers[k];
    MAP_VIEW->markerMask |= 1U << k;
    e->state = MAP_VIEW->groundCommand->opcode;
    t = arg + 0xF;
    e->left = t;
    e->life = t;
    e->iconIndex = MAP_VIEW->groundCommand->opcodeArgument;
    e->x = ((int)MAP_VIEW->groundCommand->mapX - 0x80) * 0x80;
    e->y = -MAP_VIEW->groundCommand->mapY / 10;
    e->z = ((int)MAP_VIEW->groundCommand->mapZ - 0x80) * 0x80;
    e->angles.vx = 0;
    e->angles.vy = (MAP_VIEW->groundCommand->yawDegreesOrRows * 4096) / 360;
    e->angles.vz = 0;

    for (i = 0; i < 2; i++) {
        b = ((MenuMapGraphics *)menuGraphics)->mapQuadBuffers[i];
        o = MAP_VIEW->groundCommand->slot * 0x28;
        *(short *)(b + o + 0xB9A) = 0x303F;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xB98) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x20;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xB99) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x40;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA0) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x2F;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA1) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x40;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA8) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x20;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBA9) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x31;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBB0) = (((short)e->iconIndex % 10) << 16 >> 12) + 0x2F;
        *(char *)(MAP_VIEW->groundCommand->slot * 0x28 + b + 0xBB1) = (((short)e->iconIndex / 10) << 16 >> 12) - 0x31;
    }
}

void startGroundMarkerMove(void)
{
    GroundMarker *e;
    int x, z;
    int tx, tz;
    s16 dx, dz;

    e = MAP_VIEW->markers[MAP_VIEW->groundCommand->slot];
    e->state = MAP_VIEW->groundCommand->opcode;
    e->left = MAP_VIEW->groundCommand->opcodeArgument;
    e->life = MAP_VIEW->groundCommand->opcodeArgument;
    x = MAP_VIEW->groundCommand->mapX - 0x80;
    tx = x * 128;
    z = MAP_VIEW->groundCommand->mapZ - 0x80;
    tz = z * 128;
    dx = tx - e->x;
    dz = tz - e->z;
    e->angles.vy = ratan2((s16)tx - e->x, (s16)tz - e->z);
    e->speed = SquareRoot0(dx * dx + dz * dz) / (s16)MAP_VIEW->groundCommand->opcodeArgument;
}

void appendGroundSelection(void)
{
    unsigned char *s;

    MAP_VIEW->selectionMask |= 1 << MAP_VIEW->selectionCount;
    s = MAP_VIEW->sel[MAP_VIEW->selectionCount];
    s[0] = (u8)MAP_VIEW->groundCommand->opcodeArgument;
    s[1] = MAP_VIEW->groundCommand->slot;
    MAP_VIEW->selectionCount++;
    setMenuRamp(2, 1, 0, 0x1E);
    setDrawSelectionByte(5, s[0]);
    /* Retail reads back through the preceding four-byte allocations. */
    if (MAP_VIEW->selectionCount >= 2) {
        setMenuRamp(3, 1, 0, 0x1E);
        setDrawSelectionByte(6, s[-4]);
    }
    if (MAP_VIEW->selectionCount >= 3) {
        setMenuRamp(4, 1, 0, 0x1E);
        setDrawSelectionByte(7, s[-8]);
    }
    playGameSample(0x64);
}

typedef struct {
    char pad0[0x126C];
    POLY_FT4 quad;
} MapQuadBuffer;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MapQuadBuffer, quad) == 0x126C, "map quad");
_Static_assert(__builtin_offsetof(GroundView, rowCount) == 0x84, "map rows");
#endif

void setGroundQuadRows(void)
{
    int i;
    MapQuadBuffer *e;

    MAP_VIEW->f8C = (s16)MAP_VIEW->groundCommand->opcodeArgument;
    MAP_VIEW->rowCount = MAP_VIEW->groundCommand->yawDegreesOrRows;
    MAP_VIEW->f88 = 0;
    for (i = 0; i < 2; i++) {
        e = (MapQuadBuffer *)OVL2_GS->graphicsBuffers[i];
        e->quad.x0 = 0x20;
        e->quad.y0 = 0x12C;
        e->quad.x1 = 0x120;
        e->quad.y1 = 0x12C;
        e->quad.x2 = 0x20;
        e->quad.y2 = MAP_VIEW->rowCount * 0x18 + 0x12C;
        e->quad.x3 = 0x120;
        e->quad.y3 = MAP_VIEW->rowCount * 0x18 + 0x12C;
        e->quad.u0 = 0;
        e->quad.v0 = MAP_VIEW->firstRow * 0xC;
        e->quad.u1 = 0xFF;
        e->quad.v1 = MAP_VIEW->firstRow * 0xC;
        e->quad.u2 = 0;
        e->quad.v2 = MAP_VIEW->firstRow * 0xC + (MAP_VIEW->rowCount * 0xC - 2);
        e->quad.u3 = 0xFF;
        e->quad.v3 = MAP_VIEW->firstRow * 0xC + (MAP_VIEW->rowCount * 0xC - 2);
    }
}

void startMapTargetMove(void) {
    char *q;
    int s1;
    int s0;
    int t;

    MAP_VIEW->targetTicks = (s16)MAP_VIEW->groundCommand->opcodeArgument;
    q = (char *)MAP_VIEW->groundCommand;
    s1 = (((GroundCommand *)q)->mapX - 0x80) * 128 - MAP_VIEW->targetX;
    s0 = (((GroundCommand *)q)->mapZ - 0x80) * 128 - MAP_VIEW->targetZ;
    t = s1 * s1;
    MAP_VIEW->targetSpeed = SquareRoot0(t + s0 * s0) / MAP_VIEW->targetTicks;
    MAP_VIEW->targetHeading = ratan2(s1, s0);
}

void setMapTargetPosition(void)
{
    GroundView *p = (GroundView *)groundView;
    int x;

    x = p->groundCommand->mapX;
    p->targetY = 0;
    p->targetX = (x - 0x80) << 7;
    x = p->groundCommand->mapZ;
    p->targetZ = (x - 0x80) << 7;
}

void setGroundTimer(void)
{
    GroundView *p = MAP_VIEW;
    GroundCommand *t;
    int v;

    v = p->groundCommand->mapX;
    p->timer.vx = (v - 0x80) * 128;
    t = p->groundCommand;
    p->timer.vy = t->mapY;
    v = t->mapZ;
    p->timer.vz = (v - 0x80) * 128;
    p->seconds = (s16)t->opcodeArgument;
}

void stepGroundMarkerPositions(void)
{
    GroundMarker *m;
    int i;
    int dx, dz;

    for (i = 0; i < 32; i++) {
        m = MAP_VIEW->markers[i];
        if (m->state == 2 && m->left > 0) {
            dx = m->speed * rsin(m->angles.vy) / 4096;
            dz = m->speed * rcos(m->angles.vy) / 4096;
            m->x += dx;
            m->z += dz;
            m->left--;
        }
    }
}

void updateGroundMarkers(void)
{
    stepGroundMarkerPositions();
}

typedef struct {
    char pad0[0xB8C];
    POLY_FT4 marks[32];
} MarkerPackets;

#define SPAN(m) (((m)->life - (m)->left) * 128 / (m)->life)
#define NSPAN(m) (-(((m)->life - (m)->left) * 128) / (m)->life)

void drawGroundMarkers(void)
{
    SVECTOR sv[4];
    SVECTOR sxy[4];
    MATRIX local;
    MATRIX screen;
    VECTOR pos;
    long p;
    long flag;
    long otz;
    MarkerPackets *buf;
    GroundMarker *m;
    int i;

    buf = (MarkerPackets *)menuGraphics[0x10];
    for (i = 0; i < 32; i++) {
        GroundView *g = (GroundView *)groundView;

        if (!((g->markerMask >> i) & 1)) {
            continue;
        }
        m = g->markers[i];
        m->sx = -1;
        m->sy = -1;
        if (abs(m->x - g->targetX) > 0x400) {
            continue;
        }
        if (abs(m->z - g->targetZ) > 0x400) {
            continue;
        }
        if (m->state == 1 && m->left > 0) {
            sv[0].vx = NSPAN(m);
            sv[0].vy = 0;
            sv[0].vz = SPAN(m);
            sv[1].vx = SPAN(m);
            sv[1].vy = 0;
            sv[1].vz = SPAN(m);
            sv[2].vx = NSPAN(m);
            sv[2].vy = 0;
            sv[2].vz = NSPAN(m);
            sv[3].vx = SPAN(m);
            sv[3].vy = 0;
            sv[3].vz = NSPAN(m);
            m->left--;
        } else {
            sv[0].vx = -0x80;
            sv[0].vy = 0;
            sv[0].vz = 0x80;
            sv[1].vx = 0x80;
            sv[1].vy = 0;
            sv[1].vz = 0x80;
            sv[2].vx = -0x80;
            sv[2].vy = 0;
            sv[2].vz = -0x80;
            sv[3].vx = 0x80;
            sv[3].vy = 0;
            sv[3].vz = -0x80;
        }
        func_800A79A8(&m->angles, &local);
        pos.vx = m->x;
        pos.vy = m->y;
        pos.vz = m->z;
        func_800A6ED8(&local, &pos);
        gte_MulMatrix0(&MAP_VIEW->viewMatrix, &local, &screen);
        gte_SetTransMatrix(&MAP_VIEW->viewMatrix);
        gte_ldlv0((char *)&local + 20);
        gte_rtv0tr();
        gte_stlvnl((char *)&screen + 20);
        gte_SetRotMatrix(&screen);
        gte_SetTransMatrix(&screen);
        gte_ldv3(&sv[0], &sv[1], &sv[2]);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        gte_ldv0(&sv[3]);
        gte_rtps();
        gte_stsxy(&sxy[3]);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        m->sx = (sxy[0].vx + sxy[3].vx) / 2;
        m->sy = (sxy[0].vy + sxy[3].vy) / 2;
        setXY4(&buf->marks[i], sxy[0].vx, sxy[0].vy, sxy[1].vx, sxy[1].vy, sxy[2].vx, sxy[2].vy, sxy[3].vx, sxy[3].vy);
        addPrim(menuGraphics[5], &buf->marks[i]);
    }
}

void drawGroundMarkerLayer(void) {
    drawGroundMarkers();
}

#define MAP_N (MAP_VIEW->selectionCount)
#define MAP_HIDE (MAP_VIEW->hide)
#define MAP_FRAME (*(int *)(gameDisplayState + 4))
#define MAP_P1 (MAP_N > 1 || (MAP_N == 1 && a != 1))
#define MAP_P2 (MAP_N > 2 || (MAP_N == 2 && b != 1))

void drawGroundSelectionSprites(void)
{
    Ovl2PrimSrc2 box; /* filled but never drawn in retail */
    int a, b, c;
    int ta, tb;
    SPRT *sa;
    SPRT *sb;
    DR_MODE *m;
    u_long *ot;
    GroundMarker *e;

    a = getMenuRampState(2);
    b = getMenuRampState(3);
    c = getMenuRampState(4);
    ta = getMenuRampValue(3);
    tb = getMenuRampValue(4);
    sa = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x8D4));
    m = (DR_MODE *)(groundView + (MAP_FRAME * 0x24 + 0x924));
    sb = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x96C));
    ot = OVL2_GS->activeOrderingTable + 1;
    addPrim(ot, m);
    m++;
    box.r = 0x80;
    box.g = 0x80;
    box.b = 0x80;
    box.abe = 0;
    if (MAP_P1) {
        if (b == 0 || b == 2) {
            sa->u0 = (MAP_N - 1) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 1) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            sa->y0 = 0x49;
            sb->u0 = (MAP_N - 1) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = (((MAP_N - 1) / 4 + 0x33) << 6) | 0x19;
            sb->x0 = 0x11;
            sb->y0 = 0x93;
            e = MAP_VIEW->markers[*MAP_VIEW->sel[MAP_N - 1]];
            box.x0 = 0x4D;
            box.y0 = 0x6D;
            box.x1 = e->sx;
            box.y1 = e->sy;
        } else {
            int dy;

            sa->u0 = (MAP_N - 2) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 2) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            dy = ta * 0x6B / 0x1E;
            sa->y0 = dy + 0x49;
            sb->u0 = (MAP_N - 2) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = GetClut(0x190, (MAP_N - 2) / 4 + 0x33);
            sb->x0 = 0x11;
            sb->y0 = dy + 0x93;
        }
    }
    sa++;
    sb++;
    if (MAP_P2) {
        if (c == 0 || c == 2) {
            sa->u0 = (MAP_N - 2) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 2) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            sa->y0 = 0xB4;
            sb->u0 = (MAP_N - 2) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = (((MAP_N - 2) / 4 + 0x33) << 6) | 0x19;
            sb->x0 = 0x11;
            sb->y0 = 0xFE;
        } else {
            int dy;

            sa->u0 = (MAP_N - 3) % 4 * 0x3C;
            sa->v0 = 0xBB;
            sa->clut = (((MAP_N - 3) / 4 + 0x10) << 6) | 0x1B;
            sa->x0 = 0x11;
            dy = tb * 0x137 / 0x1E;
            sa->y0 = dy + 0xB4;
            sb->u0 = (MAP_N - 3) % 4 * 0x38 + 0x20;
            sb->v0 = 0xB4;
            sb->clut = (((MAP_N - 3) / 4 + 0x33) << 6) | 0x19;
            sb->x0 = 0x11;
            sb->y0 = dy + 0xFE;
        }
    }
    sa = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x8D4));
    if (MAP_P1 && MAP_HIDE == 0) {
        addPrim(ot, sa);
        sa++;
    }
    if (MAP_P2 && MAP_HIDE == 0)
        addPrim(ot, sa);
    if (MAP_HIDE == 0) {
        addPrim(ot, m);
        m++;
    }
    sa = (SPRT *)(groundView + (MAP_FRAME * 0x28 + 0x96C));
    if (MAP_P1 && MAP_HIDE == 0) {
        addPrim(ot, sa);
        sa++;
    }
    if (MAP_P2 && MAP_HIDE == 0)
        addPrim(ot, sa);
    addPrim(ot, m);
}

extern unsigned char *groundShadeMap;

int getGroundCornerShade(int cx, int cy, short corner)
{
    short x = cx;
    short y = cy;
    short index;

    if (corner == 1)
        x = cx + 1;
    if (corner == 2)
        y = cy + 1;
    if (corner == 3) {
        x++;
        y++;
    }
    index = (x + 0x80 + (y + 0x80) * 258) / 2;
    return ((groundShadeMap[index] >> ((x & 1) << 2)) & 0xF) << 7;
}

/* A quad with its map cell, the two split fractions and per-corner shade levels. */
typedef struct {
    s16 x, y;
    s16 tu;
    s16 tv;
    s16 shade[4];
    CVECTOR col[4];
    SVECTOR pos[4];
} ShadeQuad;

/* Moves colour d towards s by t/128 per channel, keeping d's code byte. */
#define BLEND(d, s, t) \
    *(u_long *)&(d) = ((d).r + ((s).r - (d).r) * (t) / 128) | \
                      (((d).g + ((s).g - (d).g) * (t) / 128) << 8) | \
                      (((d).b + ((s).b - (d).b) * (t) / 128) << 16) | ((d).cd << 24)

/* Projects the quad's corners into the packet (the first only when the
   quad was split along u), looks up the four corner colours by shade level
   and blends them along the split edges. */
void projectAndShadeGroundQuad(ShadeQuad *q, POLY_G4 *o, short su, short sv)
{
    long p;
    long flag;
    long otz;

    if (su == -8) {
        gte_ldv0(&q->pos[0]);
        gte_rtps();
        gte_stsxy(&o->x0);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
    } else {
        gte_swc2o(&o->x0, 12, 0);
    }
    gte_ldv3(&q->pos[1], &q->pos[2], &q->pos[3]);
    gte_rtpt();
    gte_swc2o(&o->x1, 12, 0);
    gte_swc2o(&o->x2, 13, 0);
    gte_stsxy(&o->x3);
    gte_stszotz(&otz);
    *(int *)&q->col[0] = ((int *)(groundView + 0x894))[q->shade[0] / 128];
    *(int *)&q->col[1] = ((int *)(groundView + 0x894))[q->shade[1] / 128];
    *(int *)&q->col[2] = ((int *)(groundView + 0x894))[q->shade[2] / 128];
    *(int *)&q->col[3] = ((int *)(groundView + 0x894))[q->shade[3] / 128];
    if (su == -8) {
        BLEND(q->col[0], q->col[1], q->tu);
        BLEND(q->col[2], q->col[3], q->tu);
    }
    if (sv == -8) {
        BLEND(q->col[0], q->col[2], q->tv);
        BLEND(q->col[1], q->col[3], q->tv);
    }
    if (su == 8) {
        BLEND(q->col[1], q->col[0], q->tu - 0x80);
        BLEND(q->col[3], q->col[2], q->tu - 0x80);
    }
    if (sv == 8) {
        BLEND(q->col[2], q->col[0], q->tv - 0x80);
        BLEND(q->col[3], q->col[1], q->tv - 0x80);
    }
    *(u_long *)&o->r0 = *(u_long *)&q->col[0] | (o->code << 24);
    *(u_long *)&o->r1 = *(u_long *)&q->col[1];
    *(u_long *)&o->r2 = *(u_long *)&q->col[2];
    *(u_long *)&o->r3 = *(u_long *)&q->col[3];
}

/* The draw area set before the ground grid: x 84, y 0, 150 by 256. */
const short groundGridDrawArea[4] = { 0x54, 0, 0x96, 0x100 };

/* Shade level (0 to 0x780) of map cell (cx, cy): the map is 258 cells wide
   with its origin at (0x80, 0x80), one nibble per cell. */
#define SHADE(cx, cy) \
    (((groundShadeMap[((cx) + 0x80 + ((cy) + 0x80) * 258) / 2] >> (((cx) & 1) * 4)) & 0xF) << 7)
#define OT ((u_long *)menuGraphics[5])
#define TIME menuGraphics[0x14]
#define BASE (*(u16 *)(menuGraphics[0x5B] + 0x42))

/* Draws the 17 by 17 ground grid around the view point as shaded quads into
   the packet buffer and returns the next free packet. Each cell's corners
   take their height and colour from the shade map; the cells on the four
   edges are clipped to the grid's fractional position (tu, tv). After frame
   0x3C a textured panel slides in over it, with a fading tile while it
   settles. */
/* The map dispatcher passes the packet cursor and current ordering table.
   This pass reads the table through OT so it sees any change to the global. */
int *drawGroundGridAndIntro(int *prim, u_long *ot)
{
    SVECTOR pts[4];
    long otz;
    ShadeQuad *q;
    POLY_G4 *o;
    short i, j;

    SetDrawArea((DR_AREA *)prim, (RECT *)groundGridDrawArea);
    addPrim(OT + 0xFF, prim);
    prim += 3;
    VSync(1);
    if (groundView[0x9D4] != 0 || TIME >= 0x53) {
        q = (ShadeQuad *)0x1F800000;
        gte_SetRotMatrix(&MAP_VIEW->viewMatrix);
        gte_SetTransMatrix(&MAP_VIEW->viewMatrix);
        for (i = -8; i < 9; i++) {
            q->y = i + MAP_VIEW->targetZ / 128;
            q->tv = MAP_VIEW->targetZ % 128;
            if (MAP_VIEW->targetZ < 0) {
                q->y--;
                q->tv += 0x80;
            }
            for (j = -8; j < 9; j++) {
                otz = MAP_VIEW->targetX;
                q->x = j + otz / 128;
                q->tu = otz % 128;
                if (otz < 0) {
                    q->x--;
                    q->tu += 0x80;
                }
                o = (POLY_G4 *)prim;
                prim += 9;
                if (j == -8) {
                    q->shade[0] = SHADE(q->x, q->y);
                    q->pos[0].vx = q->x * 128;
                    q->pos[0].vy = -q->shade[0];
                    q->pos[0].vz = q->y * 128;
                } else {
                    *(int *)&q->pos[0].vx = *(int *)&q->pos[1].vx;
                    *(int *)&q->pos[0].vz = *(int *)&q->pos[1].vz;
                    q->shade[0] = q->shade[1];
                }
                q->shade[1] = SHADE(q->x + 1, q->y);
                q->shade[2] = SHADE(q->x, q->y + 1);
                q->shade[3] = SHADE(q->x + 1, q->y + 1);
                q->pos[1].vx = (q->x + 1) * 128;
                q->pos[1].vy = -q->shade[1];
                q->pos[1].vz = q->y * 128;
                q->pos[2].vx = q->x * 128;
                q->pos[2].vy = -q->shade[2];
                q->pos[2].vz = (q->y * 128) + 0x80;
                q->pos[3].vx = (q->x + 1) * 128;
                q->pos[3].vy = -q->shade[3];
                q->pos[3].vz = (q->y * 128) + 0x80;
                if (j == -8) {
                    q->pos[0].vx += q->tu;
                    q->pos[2].vx += q->tu;
                    q->shade[0] += (q->shade[1] - q->shade[0]) * q->tu / 128;
                    q->shade[2] += (q->shade[3] - q->shade[2]) * q->tu / 128;
                    q->pos[0].vy = -q->shade[0];
                    q->pos[2].vy = -q->shade[2];
                }
                if (j == 8) {
                    q->pos[1].vx += q->tu - 0x80;
                    q->pos[3].vx += q->tu - 0x80;
                    q->shade[1] += (q->shade[1] - q->shade[0]) * (q->tu - 0x80) / 128;
                    q->shade[3] += (q->shade[3] - q->shade[2]) * (q->tu - 0x80) / 128;
                    q->pos[1].vy = -q->shade[1];
                    q->pos[3].vy = -q->shade[3];
                }
                if (i == -8) {
                    q->pos[0].vz += q->tv;
                    q->pos[1].vz += q->tv;
                    q->shade[0] += (q->shade[2] - q->shade[0]) * q->tv / 128;
                    q->shade[1] += (q->shade[3] - q->shade[1]) * q->tv / 128;
                    q->pos[0].vy = -q->shade[0];
                    q->pos[1].vy = -q->shade[1];
                }
                if (i == 8) {
                    q->pos[2].vz += q->tv - 0x80;
                    q->pos[3].vz += q->tv - 0x80;
                    q->shade[2] += (q->shade[2] - q->shade[0]) * (q->tv - 0x80) / 128;
                    q->shade[3] += (q->shade[3] - q->shade[1]) * (q->tv - 0x80) / 128;
                    q->pos[2].vy = -q->shade[2];
                    q->pos[3].vy = -q->shade[3];
                }
                if (j == -8) {
                    gte_ldv0(&q->pos[0]);
                    gte_rtps();
                    gte_stsxy(&o->x0);
                } else {
                    gte_swc2o(&o->x0, 12, 0);
                }
                gte_ldv3(&q->pos[1], &q->pos[2], &q->pos[3]);
                gte_rtpt();
                *(int *)&q->col[0] = ((int *)(groundView + 0x894))[q->shade[0] / 128];
                *(int *)&q->col[1] = ((int *)(groundView + 0x894))[q->shade[1] / 128];
                *(int *)&q->col[2] = ((int *)(groundView + 0x894))[q->shade[2] / 128];
                *(int *)&q->col[3] = ((int *)(groundView + 0x894))[q->shade[3] / 128];
                gte_swc2o(&o->x1, 12, 0);
                gte_swc2o(&o->x2, 13, 0);
                gte_stsxy(&o->x3);
                gte_stszotz(&otz);
                if (j == -8) {
                    BLEND(q->col[0], q->col[1], q->tu);
                    BLEND(q->col[2], q->col[3], q->tu);
                }
                if (i == -8) {
                    BLEND(q->col[0], q->col[2], q->tv);
                    BLEND(q->col[1], q->col[3], q->tv);
                }
                if (j == 8) {
                    BLEND(q->col[1], q->col[0], q->tu - 0x80);
                    BLEND(q->col[3], q->col[2], q->tu - 0x80);
                }
                if (i == 8) {
                    BLEND(q->col[2], q->col[0], q->tv - 0x80);
                    BLEND(q->col[3], q->col[1], q->tv - 0x80);
                }
                *(u_long *)&o->r0 = *(u_long *)&q->col[0] | 0x38000000;
                *(u_long *)&o->r1 = *(u_long *)&q->col[1];
                *(u_long *)&o->r2 = *(u_long *)&q->col[2];
                *(u_long *)&o->r3 = *(u_long *)&q->col[3];
                o->tag = OT[otz >> 6] | 0x08000000;
                OT[otz >> 6] = (u_long)o << 8 >> 8;
            }
        }
    }
    if (groundView[0x9D4] == 0 && TIME >= 0x3C) {
        TILE *t;
        POLY_FT4 *f;

        if (TIME < 0x42) {
            pts[0].vx = pts[2].vx = 0x9A - (TIME - 0x3C) * 8;
            pts[1].vx = pts[3].vx = TIME * 8 - 0x146;
            pts[0].vy = pts[1].vy = BASE + 0x99;
            pts[2].vy = pts[3].vy = BASE + 0x9B;
        } else if (TIME < 0x52) {
            pts[0].vx = pts[2].vx = 0x60;
            pts[1].vx = pts[3].vx = 0xE0;
            pts[0].vy = pts[1].vy = BASE + 0x9A - (TIME - 0x42) * 8;
            pts[2].vy = pts[3].vy = (TIME - 0x42) * 8 + (BASE + 0x9A);
        } else {
            pts[0].vx = pts[2].vx = 0x60;
            pts[1].vx = pts[3].vx = 0xE0;
            pts[0].vy = pts[1].vy = BASE + 0x1A;
            pts[2].vy = pts[3].vy = BASE + 0x11A;
        }
        if (TIME == 0x3C) {
            playGameSample(100);
        }
        if (TIME == 0x52) {
            playGameSample(0x66);
        }
        if ((unsigned)(TIME - 0x52) < 0x20) {
            t = (TILE *)prim;
            prim += 4;
            setlen(t, 3);
            setcode(t, 0x62);
            t->x0 = MAP_VIEW->targetX / 256 + 0x92;
            t->y0 = 0x9A - (MAP_VIEW->targetZ / 256 + 8) * 2;
            t->w = 0x10;
            t->h = 0x20;
            t->r0 = -0x80 - (TIME - 0x52) * 2;
            t->g0 = -0x80 - (TIME - 0x52) * 2;
            t->b0 = -0x80 - (TIME - 0x52) * 2;
            addPrim(OT + 0xFF, t);
        }
        f = (POLY_FT4 *)prim;
        prim += 10;
        setPolyFT4(f);
        f->x0 = pts[0].vx;
        f->y0 = pts[0].vy;
        f->x1 = pts[1].vx;
        f->y1 = pts[1].vy;
        f->x2 = pts[2].vx;
        f->y2 = pts[2].vy;
        f->x3 = pts[3].vx;
        f->y3 = pts[3].vy;
        if (TIME < 0x52) {
            f->r0 = 0x80;
            f->g0 = 0x80;
            f->b0 = 0x80;
        } else if (TIME < 0x72) {
            f->r0 = -0x80 - (TIME - 0x52) * 4;
            f->g0 = -0x80 - (TIME - 0x52) * 4;
            f->b0 = -0x80 - (TIME - 0x52) * 4;
        } else {
            f->r0 = 0;
            f->g0 = 0;
            f->b0 = 0;
        }
        f->tpage = 0x25;
        f->clut = 0x5714;
        f->u1 = 0x7F;
        f->v2 = 0x7F;
        f->u3 = 0x7F;
        f->v3 = 0x7F;
        f->u0 = 0;
        f->v0 = 0;
        f->v1 = 0;
        f->u2 = 0;
        addPrim(OT + 0xFF, f);
    }
    return prim;
}

#undef SHADE
#undef OT
#undef TIME
#undef BASE
#undef BLEND

/* The timer uses the text helpers and passes the packet cursor through. */
int *drawGroundTimer(int *prim, u_long *ot)
{
    int sp20;
    int sp1C;
    int sp18;
    short sp10[2];

    if (MAP_VIEW->seconds >= 0) {
        gte_SetRotMatrix(&MAP_VIEW->viewMatrix);
        gte_SetTransMatrix(&MAP_VIEW->viewMatrix);
        gte_ldv0(&MAP_VIEW->timer);
        gte_rtps();
        gte_stsxy(sp10);
        gte_stdp(&sp18);
        gte_stflg(&sp1C);
        gte_stszotz(&sp20);
        setOverlayTextPosition(sp10[0] - 10, sp10[1]);
        setOverlayTextColor(0x80, 0x80, 0x80);
        printOverlayQuadText("%2d:%2d", MAP_VIEW->seconds / 60, MAP_VIEW->seconds % 60);
    }
    return prim;
}

int stepMapTarget(void)
{
    int dx, dz;

    if (MAP_VIEW->targetTicks <= 0)
        return 0;
    dx = MAP_VIEW->targetSpeed * rsin(MAP_VIEW->targetHeading) / 4096;
    dz = MAP_VIEW->targetSpeed * rcos(MAP_VIEW->targetHeading) / 4096;
    MAP_VIEW->targetX += dx;
    MAP_VIEW->targetZ += dz;
    MAP_VIEW->targetTicks--;
    return 1;
}

void groundCommandNoOp8(void) {
}

void stepGroundViewFrame(void)
{
    while (MAP_VIEW->groundCommand->frame == menuGraphics[0x14]) {
        groundCommandSteps.dispatch[MAP_VIEW->groundCommand->opcode](MAP_VIEW->groundCommand->frame);
        MAP_VIEW->groundCommand++;
    }
    stepMapTarget();
    updateGroundMarkers();
    menuGraphics[0x14]++;
}

void allocateGroundMarkers(void)
{
    int i;
    GroundMarker *m;

    for (i = 0; i < 32; i++) {
        m = (GroundMarker *)allocResidentBytes(sizeof(*m));
        MAP_VIEW->markers[i] = m;
        m->left = 0;
        m->life = 0;
        m->state = -1;
        m->sx = -1;
        m->sy = -1;
    }
}

void allocateMapSelectionSlots(void)
{
    int i;

    MAP_VIEW->selectionMask = 0;
    for (i = 0; i < 8; i++) {
        u8 *v = (u8 *)allocResidentBytes(4);
        MAP_VIEW->sel[i] = v;
    }
}

void rewindMapArena(void)
{
    setResidentArenaCursor((int)groundView);
}

void beginMapIntro(void)
{
    char *p;
    int i;

    p = groundView;
    p[0x9D5] = 1;
    menuGraphics[0x14] = 0;
    setMenuRamp(1, 1, 0, 0x78);
    for (i = 2; i < 5; i++) {
        setDrawSelectionByte(i, 0);
    }
}

void stepMapIntro(void)
{
    int t;

    updateGroundViewCamera();
    t = menuGraphics[0x14];
    if (t < 0x28) {
        groundView[0x9D9] = 1;
    } else if (t < 0x10E) {
        groundView[0x9D9] = 2;
    } else {
        groundView[0x9D9] = 0;
    }
    t = menuGraphics[0x14];
    if (t >= 0x1E) {
        if (t < 0x23) {
            groundView[0x9D8] = 1;
        } else if (t < 0x2D) {
            groundView[0x9D8] = 2;
        } else if (t < 0x32) {
            groundView[0x9D8] = 3;
        } else if (t < 0x37) {
            groundView[0x9D8] = 4;
        } else {
            groundView[0x9D8] = 0;
        }
    } else {
        groundView[0x9D8] = 0;
    }
    setDrawSelectionByte(1, groundView[0x9D8]);
    if (menuGraphics[0x14] >= 0x79) {
        groundView[0x9D4]++;
        groundView[0x9D5] = 0;
    }
    if (menuGraphics[0x14] < 0x79) {
        if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)
#ifdef REGION_JPN
            && OVL2_GS->mapInput != 2
#endif
        ) {
#ifdef REGION_JPN
            OVL2_GS->mapInput = 1;
#endif
            groundView[0x9D4]++;
            groundView[0x9D5] = 0;
            resetDrawSlotOffset(0, 5);
            resetDrawSlotOffset(0, 7);
            setMenuRamp(1, 2, 0x78, 0x78);
            setDrawSelectionByte(1, 0);
            setDrawSelectionByte(2, 0);
            menuGraphics[0x69] = 0x190;
        }
    }
    menuGraphics[0x14]++;
}

/* Initialize both map buffers before the first update. */
void initMapDrawBuffers(void)
{
    short i, j;
    int k, y;
    char *b;
    DR_MODE *p;
    SPRT *q, *small;
    Ovl2QuadTail *u;
    Ovl2PrimHead *w;

    D_80112E2E = 0;
    D_80112E2C = 0;
#ifdef REGION_JPN
    OVL2_GS->mapInput = 0;
#endif
    ((GroundView *)groundView)->markerMask = 0;
    ((MenuMapGraphics *)menuGraphics)->mapFrame = 0;
    ((GroundView *)groundView)->phaseStep += 1;
    ((GroundView *)groundView)->introDrawSelection = 0;
    updateMenuStream(1, OVL2_CX->missionSlot);
    j = 0;
    do {
        i = 0;
        b = ((MenuMapGraphics *)menuGraphics)->mapQuadBuffers[j];
        do {
            u = (Ovl2QuadTail *)(i * 0x28 + (unsigned long)b);
            i++;
            w = (Ovl2PrimHead *)((char *)u + 0xB8C);
            w->len = 9;
            w->code = 0x2C;
            u->tpage = 0xF;
            w->r = 0x80;
            w->g = 0x80;
            w->b = 0x80;
        } while (i < 0x20);
        j++;
    } while (j < 2);
    for (k = 0; k < 2; k++) {
        q = (SPRT *)(groundView + (k * 0x28 + 0x8D4));
        p = (DR_MODE *)(groundView + (k * 0x24 + 0x924));
        SetDrawMode(p, 0, 0, 0, 0);
        p++;
        SetDrawMode(p, 0, 0, 0x4C, 0);
        p++;
        SetDrawMode(p, 0, 0, 0xB, 0);
        setSprt(q);
        setSemiTrans(q, 1);
        q->r0 = 0x80;
        q->g0 = 0x80;
        q->b0 = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
        q++;
        setSprt(q);
        setSemiTrans(q, 1);
        q->r0 = 0x80;
        q->g0 = 0x80;
        q->b0 = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
    }
    for (y = 0; y < 2; y++) {
        small = (SPRT *)(groundView + (y * 0x28 + 0x96C));
        setSprt(small);
        small->r0 = 0x80;
        small->g0 = 0x80;
        small->b0 = 0x80;
        small->w = 0x38;
        small->h = 0xC;
        small++;
        setSprt(small);
        small->r0 = 0x80;
        small->g0 = 0x80;
        small->b0 = 0x80;
        small->w = 0x38;
        small->h = 0xC;
    }
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
}

void startMapPlaybackCountdown(void) {
    updateMenuStream(1, OVL2_CX->missionSlot);
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
    menuGraphics[0x53] = MENU_STREAM_COUNTDOWN;
    MAP_VIEW->phaseStep += 1;
}

int stepMapPlayback(void)
{
    int v;

    updateGroundViewCamera();
    stepGroundViewFrame();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
    if (getCdStreamTicks() == 0) {
        v = *(int *)((char *)menuGraphics + 0x14C);
        if (v >= 0) {
            *(int *)((char *)menuGraphics + 0x14C) = v - 1;
            return 0;
        }
    }
    OVL2_GS->packetCursor = (int)updateAndDrawInputSprites(OVL2_GS->activeOrderingTable, (u_long *)OVL2_GS->packetCursor);
    if ((getStreamPlaybackTicks(getQueuedMenuTrackId()) == -1
         || ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0))
#ifdef REGION_JPN
        && OVL2_GS->mapInput != 2
#endif
    ) {
#ifdef REGION_JPN
        OVL2_GS->mapInput = 1;
#endif
        MAP_VIEW->phase = MAP_VIEW->phase + 1;
        MAP_VIEW->phaseStep = 0;
        MAP_VIEW->hide = 1;
        reverseDrawSlotMotion(0, 5);
        reverseDrawSlotMotion(0, 7);
        setMenuRamp(1, 3, -1, -1);
        playGameSample(0x5B);
        if ((OVL2_CX->pressed & 0x10) && (OVL2_CX->held & 0x2F) == 0)
            playGameSample(0x3C);
    }
}

void beginMapExit(void)
{
    unsigned char *p;

    p = groundView;
    p[0x9D5] = p[0x9D5] + 1;
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
}

void stepMapExit(void)
{
    updateGroundViewCamera();
    drawGroundMarkerLayer();
    drawGroundSelectionSprites();
}

/* PROTO: early zero, final void call has no result. */
int initMapScreen(void)
{
    short t;
#ifdef REGION_JPN
    /* FAKE(asm): the first release carries the track table in s0 across setup. */
    register Track *tracks __asm__("$16");
#else
    Track *tracks;
#endif

#ifdef REGION_JPN
    OVL2_GS->mapInput = 0;
#endif
    t = OVL2_CX->missionSlot;
    if (mapTracks[t].id == -1) {
        ((MenuMapGraphics *)menuGraphics)->viewerBank += 1;
        return 0;
    }
    tracks = mapTracks;
    allocateGroundView(t);
    allocateGroundMarkers();
    allocateMapSelectionSlots();
    resetGroundViewMotion();
    setMenuStreamRequestTable(tracks);
    if (mapStageAudio[OVL2_CX->missionSlot].passBundle6 == 1) {
        setInputSpriteLayout(2, 0, 0);
        ignoreMenuBundleEntry(OVL2_GS->groundBundle[6]);
    }
    if (mapStageAudio[OVL2_CX->missionSlot].passBundle6 == 0) {
        setInputSpriteLayout(2, 0, 0);
    }
    uploadMenuTimsIndividually((int *)OVL2_GS->groundBundle[3]);
    MAP_VIEW->groundCommand = OVL2_GS->viewCommands;
    while (MAP_VIEW->groundCommand->frame == -1) {
        groundCommandSteps.dispatch[MAP_VIEW->groundCommand->opcode](MAP_VIEW->groundCommand->frame);
        MAP_VIEW->groundCommand++;
    }
    MAP_VIEW->selectionCount = 0;
    initGroundShadeColors();
    ((MenuMapGraphics *)menuGraphics)->menuStep += 1;
    groundView[0x9D4] = 0;
    groundView[0x9D5] = 0;
    MAP_VIEW->hide = 0;
    setMenuRamp(2, 0, 0, 0);
    setMenuRamp(3, 0, 0, 0);
    setMenuRamp(4, 0, 0, 0);
    selectOverlayFont(7);
    setOverlayTextBlend(-1);
    configureOverlayTextTween(1, 1, 1);
    setOverlayTextTweenTime(1);
    restartMenuVoicesWithNoteOffset(0x100);
}

#define MAP_CONTEXT ((Ovl2Ctx *)gameDisplayState)

void updateMapScreen(void)
{
    TILE *q;
    TILE *t;
    POLY_FT4 *g;
    GroundMarker *e;
    short cx, cz;
    int i;

    /* PROTO: The dispatcher ignores the integer result of stepMapPlayback in the middle phase. */
    MapStep **steps = (MapStep **)&mapPhaseSteps;

    steps[MAP_VIEW->phase][MAP_VIEW->phaseStep]();
    if (MAP_VIEW->hide == 0)
        OVL2_GS->packetCursor = (int)drawGroundGridAndIntro((int *)OVL2_GS->packetCursor, (u_long *)OVL2_GS->cur_sub);
    OVL2_GS->packetCursor = (int)drawGroundTimer((int *)OVL2_GS->packetCursor, (u_long *)OVL2_GS->cur_sub);
    {
        RECT full = { 0, 0, 0x140, 0x1E0 };
        int *d;
        u_long *ot;

        d = (int *)OVL2_GS->packetCursor;
        ot = (u_long *)OVL2_GS->cur_sub;
        OVL2_GS->packetCursor = (int)(d + 3);
        SetDrawArea((DR_AREA *)d, (RECT *)&full);
        addPrim(ot, d);
    }
    if (MAP_VIEW->phase != 0 && MAP_VIEW->phaseStep != 0) {
        u_long *ot;
        int x0, x1;

        q = (TILE *)OVL2_GS->packetCursor;
        ot = (u_long *)OVL2_GS->cur_sub;
        cx = MAP_VIEW->targetX / 128 + 0x80;
        cz = -MAP_VIEW->targetZ / 128 + 0x80;
        q++; /* The marker list starts one tile past the current cursor. */
        for (i = 0; i < 0x20; i++) {
            int visible = (MAP_VIEW->markerMask >> i) & 1;
            int ox = cx - 0x80;
            u8 green = 0x60; /* FAKE(var): Keep the marker green separate from the tile command. */

            if (visible) {
                e = MAP_VIEW->markers[i];
                if ((short)e->iconIndex != 9 && (short)e->iconIndex < 0xB) {
                    int dx = (e->x / 128 - ox) / 2;
                    int dy = -e->z / 128;
                    int code; /* FAKE(var): Load the tile command after the length byte. */

                    t = q++;
                    setlen(t, 3);
                    code = 0x60;
                    setcode(t, code);
                    t->x0 = dx + 0x113;
                    t->y0 = dy - cz + 0x124;
                    t->w = 3;
                    t->h = 6;
                    switch ((short)e->iconIndex) {
                    case 0:
                    case 1:
                    case 10:
                        t->r0 = 0x38;
                        t->g0 = green;
                        t->b0 = 0xC8;
                        break;
                    case 2:
                    case 3:
                        t->r0 = 0xFF;
                        t->g0 = 0xFF;
                        t->b0 = 0xFF;
                        break;
                    case 4:
                    case 5:
                        t->r0 = 0xE8;
                        t->g0 = 0xD0;
                        t->b0 = 0x68;
                        break;
                    case 6:
                    case 7:
                        t->r0 = 0xF0;
                        t->g0 = 0x50;
                        t->b0 = 0x68;
                        break;
                    case 8:
                        t->r0 = 0x90;
                        t->g0 = 0xD0;
                        t->b0 = 0xD0;
                        break;
                    }
                    if (MAP_VIEW->hide == 0)
                        addPrim(ot, t);
                }
            }
        }
        OVL2_GS->packetCursor = (int)q;
        g = (POLY_FT4 *)q;
        q = (TILE *)(g + 1);
        setPolyFT4(g);
        x0 = 0x113 - cx / 2;
        x1 = 0x193 - cx / 2;
        g->r0 = 0x80;
        g->g0 = 0x80;
        g->b0 = 0x80;
        setXY4(g, x0, 0xA4 - cz, x1, 0xA4 - cz, x0, 0x1A4 - cz, x1, 0x1A4 - cz);
        g->tpage = 5;
        setUV4(g, 0, 0, 0x80, 0, 0, 0x80, 0x80, 0x80);
        g->clut = 0x5714;
        if (MAP_VIEW->hide == 0)
            addPrim(ot, g);
        OVL2_GS->packetCursor = (int)q;
    }
    {
        RECT view = { 0xF3, 0x64, 0x40, 0x80 };
        int *d;
        u_long *ot;

        d = (int *)OVL2_GS->packetCursor;
        ot = (u_long *)OVL2_GS->cur_sub;
        OVL2_GS->packetCursor = (int)(d + 3);
        SetDrawArea((DR_AREA *)d, (RECT *)&view);
        addPrim(ot, d);
    }
    if ((MAP_CONTEXT->pressed & 0x20) && !(MAP_CONTEXT->held & 0x5F)
#ifdef REGION_JPN
        && OVL2_GS->mapInput != 1
#endif
    ) {
#ifdef REGION_JPN
        OVL2_GS->mapInput = 2;
#endif
        setInputSpriteLayout(0xFF, 0, 0);
        if (OVL2_GS->records[0][5].phase != 2) {
            startMenuPathSprites();
            setMenuRamp(1, 3, -1, -1);
            if (MAP_VIEW->phase == 0) {
                if (OVL2_GS->records[0][5].phase == 0) {
                    OVL2_GS->transitionTick = 0;
                } else if (OVL2_GS->records[0][5].phase == 1) {
                    OVL2_GS->transitionTick = (OVL2_GS->transitionTick - 0x102) * 0x1D / 64;
                    if (OVL2_GS->transitionTick < 0)
                        OVL2_GS->transitionTick = 0;
                    if (OVL2_GS->transitionTick > 0x1D)
                        OVL2_GS->transitionTick = 0x1D;
                } else {
                    OVL2_GS->transitionTick = 0x1D;
                }
            } else {
                OVL2_GS->transitionTick = 0x1D;
            }
            reverseDrawSlotMotion(0, 5);
            reverseDrawSlotMotion(0, 7);
            playGameSample(0x5B);
            playGameSample(0x3B);
        } else {
            OVL2_GS->records[0][5].phase = 3;
            setMenuRamp(1, 0, 0, 0);
        }
        MAP_VIEW->hide = 2;
    }
    if (OVL2_GS->records[0][5].phase == 3) {
        if (MAP_VIEW->hide == 1) {
            updateMenuStream(3, MAP_CONTEXT->missionSlot);
            OVL2_GS->viewerBank = 2;
            OVL2_GS->menuStep = 0;
        }
        if (MAP_VIEW->hide == 2) {
            OVL2_GS->menuBank = 0;
            OVL2_GS->menuPhase = 0;
            OVL2_GS->menuChoice = 0;
            initDrawSlotMotion(0, 1);
            updateMenuStream(3, MAP_CONTEXT->missionSlot);
        }
        rewindMapArena();
    }
}

#undef MAP_CONTEXT

void beginMenuFadeOut(void) {
    unsigned char *p = (unsigned char *)panelMenuState;

    p[1] = p[1] + 1;
    setMenuRamp(0xF, 1, 0, 0x14);
    setMenuTrailState(3);
}

void waitForMenuEffectFade(void)
{
    if (((MenuEffectState *)menuEffects)->ringState == 0)
    {
        panelMenuState[1] = panelMenuState[1] + 1;

        if (displayControl->clearR >= 0x8F)
            menuFadeFrames = 0x20;
        else
            menuFadeFrames = 1;
    }
}

void stepMenuColorFade(void)
{
    menuFadeFrames = menuFadeFrames - 1;
    if (menuFadeFrames == 0) {
        panelMenuState[1] = panelMenuState[1] + 1;
    }
    displayControl->clearR = (menuFadeFrames * 143) / 32;
    displayControl->clearG = (menuFadeFrames * 135) / 32;
    displayControl->clearB = (menuFadeFrames * 83) / 32;
    displayControl->requestFlags |= 8;
}

void finishMenuFadeOut(void) {
    int *p;

    p = menuGraphics;
    *((char *)p + 0x7F) = 1;
    setMenuRamp(2, 0, 0, 0);
    OVL2_CX->menuModeFlags |= 2;
}
