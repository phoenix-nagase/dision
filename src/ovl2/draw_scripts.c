#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

extern int (*segmentTransforms[6])(void);

void initMenuBank5(void)
{
    Ovl2Gs *g = OVL2_GS;
    g->menuChoice = 0;
    g->animationTick = 0;
    OVL2_GS->menuPhase = 1;
}

void handleMenuBank5Cancel(void)
{
    char *a;

    a = *(char **)&gameDisplayState;
    if ((((Ovl2Ctx *)a)->pressed & 0x20) && !(((Ovl2Ctx *)a)->held & 0x5F)) {
        (*(char **)&menuGraphics)[0x7C] = 0;
        (*(char **)&menuGraphics)[0x7D] = 0;
        (*(char **)&menuGraphics)[0x7E] = 4;
    }
}

void initMenuGrid(void)
{
    int i, k;
    volatile int *p;
    POLY_FT4 *q;

    p = menuGridState;
    for (i = 0; i < 0x20; i++) {
        p[0x3C] = 0;
        p[0x1C] = 0;
        p++;
    }
    ((MenuTimer *)menuGridState)->timer = 0;
    ((MenuTimer *)menuGridState)->mode = 0;
    MENU_SELECTION_BYTES[2] = 0;
    for (k = 0; k < 2; k++) {
        q = ((MenuTimer *)menuGridState)->cells[k];
        for (i = 0; i < 273; i++, q++) {
            setPolyFT4(q);
            setSemiTrans(q, 1);
            q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80;
            q->u0 = 0xF0; q->v0 = 0x7E;
            q->u1 = 0xF8; q->v1 = 0x7E;
            q->u2 = 0xF0; q->v2 = 0x8A;
            q->u3 = 0xF8; q->v3 = 0x8A;
            q->tpage = 0x47;
            q->clut = 0x2D8;
        }
        q = &((MenuTimer *)menuGridState)->cursor[k];
        setPolyFT4(q);
        setSemiTrans(q, 0);
        q->r0 = 0x80; q->g0 = 0x80; q->b0 = 0x80;
        q->u0 = 0xD4; q->v0 = 0x1B;
        q->u1 = 0xE0; q->v1 = 0x1B;
        q->u2 = 0xD4; q->v2 = 0x2F;
        q->u3 = 0xE0; q->v3 = 0x2F;
        q->tpage = 7;
        q->clut = 0x358;
    }
}

u_long *getCurrentMenuOrderingTable(void) {
    return OVL2_GS->activeOrderingTable;
}

void setDrawScriptBank(s32 **scripts, int unused, int idx)
{
    OVL2_GS->scripts[idx & 0xFF] = scripts;
}


void allocateMenuGrid(void)
{
    int i, j, k;
    MenuGridPrefix *q;
    Ovl2Gs *g;

    menuGridState = (int *)allocResidentBytes(sizeof(MenuTimer));
    for (i = 0; i < 3; i++) {
        OVL2_DC0->entries[i] = (MenuGridEntry *)allocResidentBytes(0xD8);
        OVL2_DC0->f2C[i] = (void *)allocResidentBytes(0x48);
        q = OVL2_DC0;
        for (j = 0; j < 0x12; j++) {
            q->entries[i][j].f0 = 0;
            q->entries[i][j].f2 = 0;
        }
    }
    for (k = 0; k < 2; k++) {
        OVL2_DC0->f14[k] = (void *)allocResidentBytes(0x40);
    }
    OVL2_DC0->scrollTick = 0;
    g = OVL2_GS;
    g->pointerOrigins[0].x = 0x30;
    g->pointerOrigins[0].y = 0x83;
    g->pointerOrigins[1].x = 0x56;
    g->pointerOrigins[1].y = 0x58;
    g->pointerOrigins[2].x = 0x7C;
    g->pointerOrigins[2].y = 0x83;
    g->pointerOrigins[3].x = 0xA2;
    g->pointerOrigins[3].y = 0x58;
    for (j = 0; j < 4; j++) {
        g->pointerAngles[j] = 0xE00;
        g->pointerAngularSpeeds[j] = 0;
    }
    OVL2_DC0->segment = &OVL2_DC0->initial;
    OVL2_DC0->segment->orderingTableIndex = 1;
    OVL2_DC0->segment->transformIndex = 0;
    OVL2_DC0->ramps[0] = (s16 *)allocResidentBytes(0x20);
    OVL2_DC0->ramps[2] = (s16 *)allocResidentBytes(0x20);
    OVL2_DC0->ramps[1] = (s16 *)allocResidentBytes(0x20);
    q = OVL2_DC0;
    for (j = 0; j < 16; j++) {
        q->ramps[0][j] = 0;
        q->ramps[2][j] = 0;
        q->ramps[1][j] = 0;
    }
    OVL2_DC0->selection = (MenuDrawSelection *)allocResidentBytes(sizeof(MenuDrawSelection));
    for (j = 0; j < (int)sizeof(MenuDrawSelection); j++)
        ((u8 *)OVL2_DC0->selection)[j] = 0;
    initMenuGrid();
    OVL2_DC0->f1C = 0;
}

void setDrawSlotMotion(int a, int b, int c, short d, short e, short f)
{
    Ovl2Gs *gs = OVL2_GS;

    gs->records[a][b].phase = c;
    gs->records[a][b].offsetX = d;
    gs->records[a][b].offsetY = e;
    gs->records[a][b].velocity = f;
}

void initDrawSlotMotion(int a, unsigned int b)
{
    short x, y, z, w;

    switch (b) {
    case 0:
        z = 0; x = 0x37; w = z; y = 0xA;
        break;
    case 1:
        z = -0x149; x = 0; w = x; y = 0x19;
        break;
    case 5:
        z = 0; x = -0x1F8; w = z; y = 0x1F;
        break;
    case 8:
    case 13:
        z = 0x145; x = 0; w = x; y = -0x19;
        break;
    case 15:
        z = 0; x = 0x200; w = z; y = -0x1F;
        break;
    case 18:
    default:
        z = 0; x = z; w = z; y = z;
        break;
    }

    setDrawSlotMotion(a, b, w, z, x, y);
    OVL2_GS->transitionTick = 0;
}

void resetDrawSlotOffset(int a0, int a1)
{
    setDrawSlotMotion(a0, a1, 1, 0, 0, 0);
}

void reverseDrawSlotMotion(int a, int b)
{
    MenuDrawMotion *base = OVL2_GS->records[a];
    short e = base[b].offsetY;
    short f = -base[b].velocity;

    setDrawSlotMotion(a, b, 2, base[b].offsetX, e, f);
}

int getDrawSlotPhase(int a, int b)
{
    return OVL2_GS->records[a][b].phase;
}

void setDrawSlotOffset(int a0, int a1, short a2, short a3)
{
    setDrawSlotMotion(a0, a1, 1, a2, a3, 0);
}

int getDrawSlotOffset(int a, int b, unsigned short *out)
{
    Ovl2Gs *gs = OVL2_GS;

    out[0] = gs->records[a][b].offsetX;
    out[1] = gs->records[a][b].offsetY;
    return 1;
}

void setActiveDrawSlotMask(int bank, int mask)
{
    OVL2_GS->activeSlots[bank] = mask;
}

void setMenuRamp(int idx, int state, int value, int limit)
{
    /* The grid's pointer slots are volatile, the halfwords are ordinary data. */
    s16 *volatile *row;

    row = &OVL2_DC0->ramps[2];
    (*row)[idx] = state;
    if (limit >= 0) {
        row = &OVL2_DC0->ramps[1];
        (*row)[idx] = limit;
    }
    if (value >= 0) {
        row = &OVL2_DC0->ramps[0];
        (*row)[idx] = value;
    }
}

int getDrawSelectionByte(int idx) {
    return ((u8 *)OVL2_DC0->selection)[idx];
}

int getMenuRampState(int idx)
{
    volatile MenuGridPrefix *grid = OVL2_DC0;
    return grid->ramps[2][idx];
}

int getMenuRampValue(int idx)
{
    volatile MenuGridPrefix *grid = OVL2_DC0;
    return grid->ramps[0][idx];
}

void stepMenuRamps(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (OVL2_DC0->ramps[2][i] == 1) {
            if (OVL2_DC0->ramps[0][i] < OVL2_DC0->ramps[1][i]) {
                OVL2_DC0->ramps[0][i]++;
            } else {
                OVL2_DC0->ramps[2][i] = 2;
            }
        }

        if (OVL2_DC0->ramps[2][i] == 3) {
            if (OVL2_DC0->ramps[0][i] > 0) {
                OVL2_DC0->ramps[0][i]--;
            } else {
                OVL2_DC0->ramps[2][i] = 0;
            }
        }
    }
}

void setDrawSelectionByte(int a0, int a1)
{
    volatile MenuGridPrefix *grid = OVL2_DC0;
    ((u8 *)grid->selection)[a0] = a1;
}

void clearDrawSelectionBytes(void)
{
    int i;

    for (i = 0; i < 0x40; i++)
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[i] = 0;
}

int passSegmentUnchanged(void) { return 1; }

int expandSegmentWidthThenHeight(void)
{
    volatile int *p;
    MenuDrawPhases v;
    MenuDrawSegment *s, *t, *u;
    Ovl2Cur *pt;
    int h, f, d;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    ((Ovl2CurW *)&v)->firstPair = (unsigned short)s->firstPhaseStart | (s->firstPhaseEnd << 16);
    ((Ovl2CurW *)&v)->secondPair = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.firstPhaseStart) {
        return 0;
    }
    if (h < (short)v.firstPhaseEnd) {
        pt->rect.x = t->transformX + (pt->rect.x - t->transformX) * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        u = (MenuDrawSegment *)p[0xF];
        d = pt->rect.y - u->transformY;
        pt->rect.y = u->transformY + d / abs(d);
        pt->rect.w = pt->rect.w * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        pt->rect.h = 2;
        return 1;
    }
    if (h < (short)v.secondPhaseEnd) {
        pt->rect.y = t->transformY + (pt->rect.y - t->transformY) * (h - (short)v.firstPhaseEnd) / ((short)v.secondPhaseEnd - (short)v.firstPhaseEnd);
        pt->rect.h = pt->rect.h * (h - (short)v.firstPhaseEnd) / ((short)v.secondPhaseEnd - (short)v.firstPhaseEnd);
        return 1;
    }
    return 1;
}

int isSegmentRampComplete(void) {
    MenuGridPrefix *p = (MenuGridPrefix *)menuGridState;
    int x = p->segment->rampIndex;
    short *t = p->ramps[2];
    int v = t[x];
    return ((v ^ 2) == 0);
}

int expandSegmentWidth(void)
{
    volatile int *p;
    MenuDrawPhases v;
    MenuDrawSegment *s, *t;
    Ovl2Cur *pt;
    int h, f;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    ((Ovl2CurW *)&v)->firstPair = (unsigned short)s->firstPhaseStart | (s->firstPhaseEnd << 16);
    ((Ovl2CurW *)&v)->secondPair = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.firstPhaseStart) {
        return 0;
    }
    if (h >= (short)v.firstPhaseEnd) {
        return 1;
    }
    pt->rect.x = t->transformX + (pt->rect.x - t->transformX) * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
    pt->rect.w = pt->rect.w * (h - v.firstPhaseStart) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
    return 1;
}

int offsetSegmentLinear(void)
{
    volatile int *p;
    MenuDrawPhases v;
    MenuDrawSegment *s, *t;
    Ovl2Cur *pt;
    int h, f;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    ((Ovl2CurW *)&v)->firstPair = (unsigned short)s->firstPhaseStart | (s->firstPhaseEnd << 16);
    ((Ovl2CurW *)&v)->secondPair = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.firstPhaseStart) {
        return 0;
    }
    if (h < (short)v.firstPhaseEnd) {
        pt->rect.x += t->transformX * ((short)v.firstPhaseEnd - h) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        pt->rect.y += ((MenuDrawSegment *)p[0xF])->transformY * ((short)v.firstPhaseEnd - h) / ((short)v.firstPhaseEnd - v.firstPhaseStart);
        return 1;
    }
    return 1;
}

int offsetSegmentQuadratic(void)
{
    volatile int *p;
    union { MenuDrawPhases phases; Ovl2CurW words; } v;
    MenuDrawSegment *s, *t;
    Ovl2Cur *pt;
    int h, f, remaining, span;

    p = menuGridState;
    s = (MenuDrawSegment *)p[0xF];
    h = ((short *)p[0x14])[s->rampIndex];
    v.words.firstPair = (unsigned short)s->firstPhaseStart | ((u32)s->firstPhaseEnd << 16);
    v.words.secondPair = (unsigned short)((MenuDrawSegment *)p[0xF])->secondPhaseEnd;
    t = (MenuDrawSegment *)p[0xF];
    pt = drawScriptCursor;
    f = ((short *)p[0x16])[t->rampIndex];
    if (f == 0) {
        return 0;
    }
    if (f == 2) {
        return 1;
    }
    if (h < v.phases.firstPhaseStart) {
        return 0;
    }
    if (h < v.phases.firstPhaseEnd) {
        remaining = v.phases.firstPhaseEnd - h;
        span = v.phases.firstPhaseEnd - v.phases.firstPhaseStart;
        remaining *= remaining;
        span *= span;
        pt->rect.x += t->transformX * remaining / span;
        pt->rect.y += ((MenuDrawSegment *)p[0xF])->transformY * remaining / span;
        return 1;
    }
    return 1;
}

void *emitDrawScriptTile(void *command, u_long *ot, MenuDrawMotion *record)
{
    TILE *q;
    Ovl2PrimSrcG *r = command;
    int t;
    volatile int *p;

    command = r + 1;
    if (r->selectionIndex != 0 &&
        r->selectionValue != ((u8 *)MENU_GRID_SELECTION)[r->selectionIndex]) {
        return command;
    }
    q = (TILE *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    ((Ovl2CurW *)drawScriptCursor)->firstPair = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->secondPair = (unsigned short)r->x1 | ((u32)r->y1 << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }
    *(int *)&q->x0 = ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF) | ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16);
    *(int *)&q->w = (unsigned short)drawScriptCursor->rect.w | ((u32)drawScriptCursor->rect.h << 16);
    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 3);
    *(int *)&q->r0 = t;
    setcode(q, 0x60);
    setSemiTrans(q, r->abe);
    p = menuGridState;
    *(u_long *)q = ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] | 0x03000000;
    ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] = (u_long)q << 8 >> 8;
    return command;
}

void *emitDrawScriptSprite(void *command, u_long *ot, MenuDrawMotion *record)
{
    SPRT *q;
    Ovl2SprSrcG *r = command;
    int t;
    volatile int *p;

    command = r + 1;
    if (r->selectionIndex != 0 &&
        r->selectionValue != ((u8 *)MENU_GRID_SELECTION)[r->selectionIndex]) {
        return command;
    }
    q = (SPRT *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    ((Ovl2CurW *)drawScriptCursor)->firstPair = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->secondPair = (unsigned short)r->w | ((u32)r->h << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }
    *(int *)&q->x0 = ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF) | ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16);
    *(int *)&q->w = (((u32)r->w << 2) & 0xFFFF) | ((u32)r->h << 16);
    *(int *)&q->u0 = ((u32)(r->textureX % 64) << 2) | ((u32)(r->textureY % 256) << 8)
        | (((u32)r->clutY << 6 | ((r->clutX >> 4) & 0x3F)) << 16);
    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 4);
    *(int *)&q->r0 = t;
    setcode(q, 0x64);
    setSemiTrans(q, r->abe);
    p = menuGridState;
    *(u_long *)q = ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] | 0x04000000;
    ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] = (u_long)q << 8 >> 8;
    return command;
}

void *emitDrawModeCommand(void *command, u_long *ot, MenuDrawMotion *record)
{
    DR_MODE *prim;
    int page;
    unsigned x;
    int bits;
    unsigned short *q;
    volatile int *ctx;

    prim = (DR_MODE *)menuGridState[1];
    menuGridState[1] = (int)(prim + 1);
    q = command;
    command = (char *)command + 12;
    bits = (((unsigned char *)q)[7] & 3) << 5;
    page = q[1];
    x = q[0];
    bits |= (short)(((page & 0x100) << 16) >> 20);
    bits |= (x & 0x3FF) >> 6;
    page = bits | ((short)(page & 0x200) << 2);
    SetDrawMode(prim, 0, 0, page, 0);
    ctx = menuGridState;
    addPrim(&ot[((MenuDrawSegment *)ctx[15])->orderingTableIndex], prim);
    return command;
}

/* Source record for the scaled textured quad built by emitDrawScriptScaledQuad (0x20 bytes). */
typedef struct {
    short x0, y0;
    u8 r, g, b, abe;
    u16 clutX;
    short clutY, texX, texY;
    short w, h;
    short drawWidth, drawHeight;
    short slot, selection;
    char pad1C[2];
    u8 textureMode;
    u8 f1F;
} Ovl2SprSrcF;

#if defined(__clang__)
_Static_assert(sizeof(Ovl2SprSrcF) == 0x20, "scaled quad operand");
_Static_assert(__builtin_offsetof(Ovl2SprSrcF, textureMode) == 0x1E, "texture mode");
#endif

void *emitDrawScriptScaledQuad(void *command, u_long *ot, MenuDrawMotion *record)
{
    POLY_FT4 *q;
    Ovl2SprSrcF *r = command;
    short abe, opaque;
    int dx, span;
    short semi;
    int scale;
    int t;
    short u;
    short v;
    short w;
    short h;
    volatile int *p;

    command = r + 1;
    if (r->slot != 0 &&
        r->selection != ((u8 *)MENU_GRID_SELECTION)[r->slot]) {
        return command;
    }

    q = (POLY_FT4 *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    opaque = 255;
    abe = 0;
    semi = r->abe != opaque;
    if (r->abe != opaque)
        abe = r->abe;
    ((Ovl2CurW *)drawScriptCursor)->firstPair = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->secondPair = (unsigned short)r->drawWidth | ((u32)r->drawHeight << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }

    /* Only modes 0 and 1 set the scale. Other modes retain the caller's
       s2, which holds the script bank in runDrawScript. */
    if (r->textureMode == 0) {
        scale = 4;
    } else if (r->textureMode == 1) {
        scale = 2;
    }
    if (r->drawWidth < 0) {
        u = (short)(r->texX % 64) * scale - 1;
    } else {
        u = (short)(r->texX % 64) * scale;
    }
    if (r->drawHeight < 0) {
        v = r->texY % 256 - 1;
    } else {
        v = r->texY % 256;
    }
    span = r->w * scale;
    dx = r->drawWidth;
    w = (dx == span) ? dx : span - 1;
    if (r->drawHeight == r->h) {
        h = r->h;
    } else {
        h = r->h - 1;
    }
    if (u + w == 0x100) {
        w--;
    }
    if (v + h == 0x100) {
        h--;
    }

    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 9);
    *(int *)&q->r0 = t;
    setcode(q, 0x2C);
    setSemiTrans(q, semi);
    *(int *)&q->u0 = u | ((u32)v << 8) | (((u32)r->clutY << 6 | ((r->clutX >> 4) & 0x3F)) << 16);
    *(int *)&q->u1 = (u + w) | ((u32)v << 8)
        | (((r->textureMode & 3) << 7 | (abe & 3) << 5
            | (short)(r->texY & 0x100) >> 4 | (r->texX & 0x3FF) >> 6
            | (short)(r->texY & 0x200) << 2) << 16);
    *(int *)&q->u2 = u | ((u32)(v + h) << 8);
    *(int *)&q->u3 = (u + w) | ((u32)(v + h) << 8);

    *(int *)&q->x0 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16) | ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF);
    *(int *)&q->x1 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY) << 16) | ((drawScriptCursor->rect.x + record->offsetX + drawScriptCursor->rect.w) & 0xFFFF);
    *(int *)&q->x2 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY + drawScriptCursor->rect.h) << 16) | ((drawScriptCursor->rect.x + record->offsetX) & 0xFFFF);
    *(int *)&q->x3 = ((u32)(drawScriptCursor->rect.y + (s16)record->offsetY + drawScriptCursor->rect.h) << 16) | ((drawScriptCursor->rect.x + record->offsetX + drawScriptCursor->rect.w) & 0xFFFF);
    p = menuGridState;
    *(u_long *)q = ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] | 0x09000000;
    ot[((MenuDrawSegment *)p[0xF])->orderingTableIndex] = (u_long)q << 8 >> 8;
    return command;
}

void *skipDrawScriptOperand16(void *command, u_long *ot, MenuDrawMotion *record)
{
    int pad[6]; /* FAKE(pad): frame size; no instruction touches it */
    (void)pad; /* FAKE(expr): the cast uses the local so it is kept */
    return (char *)command + 16;
}

void *selectDrawScriptSegment(void *command, u_long *ot, MenuDrawMotion *record)
{
    MenuDrawSegment *segment = command;

    ((MenuGridPrefix *)menuGridState)->segment = segment;
    return segment + 1;
}

void *emitDrawScriptLine(void *command, u_long *ot, MenuDrawMotion *record)
{
    LINE_F2 *q;
    Ovl2PrimSrcG *r = command;
    int t;

    command = r + 1;
    if (r->selectionIndex != 0 &&
        r->selectionValue != ((u8 *)MENU_GRID_SELECTION)[r->selectionIndex]) {
        return command;
    }
    q = (LINE_F2 *)menuGridState[1];
    menuGridState[1] = (int)(q + 1);
    ((Ovl2CurW *)drawScriptCursor)->firstPair = (unsigned short)r->x0 | ((u32)r->y0 << 16);
    ((Ovl2CurW *)drawScriptCursor)->secondPair = (unsigned short)r->x1 | ((u32)r->y1 << 16);
    if (segmentTransforms[((MenuDrawSegment *)menuGridState[0xF])->transformIndex]() == 0) {
        return command;
    }
    q->x0 = drawScriptCursor->line.x0 + record->offsetX;
    q->y0 = drawScriptCursor->line.y0 + (s16)record->offsetY;
    q->x1 = drawScriptCursor->line.x1 + record->offsetX;
    q->y1 = drawScriptCursor->line.y1 + (s16)record->offsetY;
    t = r->r | (r->g << 8) | (r->b << 16);
    setlen(q, 3);
    *(int *)&q->r0 = t;
    setcode(q, 0x40);
    setSemiTrans(q, r->abe);
    addPrim(&ot[((MenuDrawSegment *)menuGridState[0xF])->orderingTableIndex], q);
    return command;
}

void drawBank0Slot0MotionNoOp(int unused) {
}

/* These handlers add the byte stride before the bank pointer. */
#define BANK0_MOTION(gs, slot) ((MenuDrawMotion *)((slot) * sizeof(MenuDrawMotion) + (unsigned long)(gs)->records[0]))

int stepDrawSlot1HorizontalMotion(int a)
{
    MenuDrawMotion *r;
    MenuDrawMotion *r2;
    int t;
    Ovl2Gs *base = OVL2_GS;

    r = BANK0_MOTION(base, a);
    switch (r->phase) {
    case 0:
        t = base->transitionTick;
        if (t > 0) {
            if (t < 0x1B) {
                r->offsetX += r->velocity;
                r2 = BANK0_MOTION(OVL2_GS, a);
                if ((short)r2->velocity > 0)
                    r2->velocity -= 1;
            } else if (t < 0x1D) {
                r->offsetX += 3;
            } else if (t < 0x1F) {
                if (t == 0x1D)
                    playGameSample(0x5C);
                BANK0_MOTION(OVL2_GS, a)->offsetX -= 1;
            } else {
                r->velocity = 0;
                BANK0_MOTION(base, a)->phase = 1;
            }
        }
        break;
    case 1:
        break;
    case 2:
        r->offsetX -= r->velocity;
        r2 = BANK0_MOTION(OVL2_GS, a);
        if (r2->offsetX >= -0x13F)
            r2->velocity += 2;
        else
            r2->phase = 3;
        break;
    }
}

/* PROTO: the result register stays live for delay slots. Callers ignore it. */
int stepMenuRecord5(int a)
{
    MenuDrawMotion *r;
    int t;
    Ovl2Gs *base = OVL2_GS;

    r = (MenuDrawMotion *)(a * sizeof(*r) + (unsigned long)base->records[0]);
    switch (r->phase) {
    case 0:
        if (base->transitionTick == 0x2B)
            playGameSample(0x5C);
        base = OVL2_GS;
        t = base->transitionTick;
        if (t < 0x1F) {
            base->records[0][a].offsetY += base->records[0][a].velocity;
            if ((short)base->records[0][a].velocity > 0)
                base->records[0][a].velocity -= 1;
        } else if (t < 0x21) {
            base->records[0][a].offsetY += 8;
        } else if (t < 0x23) {
            base->records[0][a].offsetY -= 4;
        } else {
            base->records[0][a].phase = 1;
            *(short *)&base->records[0][7].velocity = -0x2C;
        }
        if (OVL2_GS->transitionTick == 0x21)
            playGameSample(0x5C);
        OVL2_GS->transitionTick++;
        break;
    case 1:
        t = base->transitionTick;
        if (t < 0x190)
            base->transitionTick = t + 1;
        break;
    case 2:
        r->offsetY += r->velocity;
        if ((short)base->records[0][a].offsetY >= -0x1DF)
            base->records[0][a].velocity -= 2;
        else
            base->records[0][a].phase = 3;
        if (OVL2_GS->transitionTick > 0)
            OVL2_GS->transitionTick--;
        break;
    }
}

void stepDrawSlot7VerticalMotion(int a)
{
    MenuDrawMotion *r;
    MenuDrawMotion *r2;
    MenuDrawMotion *r3;
    int t;
    Ovl2Gs *base = OVL2_GS;


    r = BANK0_MOTION(base, a);
    switch (r->phase) {
    case 0:
        t = OVL2_GS->records[0][5].phase;
        if (t == 1) {
            r->offsetY += r->velocity;
            r2 = BANK0_MOTION(OVL2_GS, a);
            if ((short)r2->offsetY < 0)
                r2->offsetY = 0;
            r3 = BANK0_MOTION(OVL2_GS, a);
            if ((short)r3->velocity < 0)
                r3->velocity += 2;
            else
                r3->phase = t;
        }
        break;
    case 1:
        if ((short)r->offsetY < 0)
            r->offsetY = 0;
        break;
    case 2:
        r->offsetY += r->velocity;
        r2 = BANK0_MOTION(OVL2_GS, a);
        if ((short)r2->offsetY < 0x1E0)
            r2->velocity += 4;
        else
            r2->phase = 3;
        break;
    }
}

#define PAD_HELD_E08D4 (*(u32 *)(gameDisplayState + 0x128))
#define PAD_TRIG_E08D4 (*(u32 *)(gameDisplayState + 0x12C))

/* PROTO: no return statement; the result register is live at the end, which keeps the branch delay slots empty. */
int stepBank0DrawSlotMotion(int a)
{
    switch (a) {
    case 0:
        drawBank0Slot0MotionNoOp(a);
        break;
    case 1:
        stepDrawSlot1HorizontalMotion(a);
        break;
    case 5:
        stepMenuRecord5(a);
        break;
    case 11: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        MenuDrawMotion *r3;
        Ovl2Gs *base = OVL2_GS;

        r = BANK0_MOTION(base, a);
        switch (r->phase) {
        case 0:
            r->offsetX += r->velocity;
            r = BANK0_MOTION(base, a);
            if ((short)r->velocity < 0)
                r->velocity += 1;
            r3 = BANK0_MOTION(OVL2_GS, a);
            if ((short)r3->velocity == 0)
                r3->phase = 1;
            break;
        case 1:
            break;
        case 2:
            r->offsetX += r->velocity;
            BANK0_MOTION(base, a)->velocity += 1;
            r2 = BANK0_MOTION(base, a);
            if ((short)r2->velocity >= 0x1A)
                r2->phase = 3;
            break;
        }
        break;
    }
    case 12: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        MenuDrawMotion *r3;
        MenuDrawMotion *r4;
        MenuDrawMotion *r5;
        Ovl2Gs *base = OVL2_GS;

        r = BANK0_MOTION(base, a);
        switch (r->phase) {
        case 0:
            r->offsetX += r->velocity;
            r = BANK0_MOTION(base, a);
            if ((short)r->velocity > 0)
                r->velocity -= 1;
            r3 = BANK0_MOTION(OVL2_GS, a);
            if ((short)r3->velocity == 0)
                r3->phase = 1;
            if ((PAD_HELD_E08D4 & 8) && (PAD_TRIG_E08D4 & 8)) {
                r4 = BANK0_MOTION(OVL2_GS, a);
                r4->velocity = -r4->velocity;
                BANK0_MOTION(OVL2_GS, a)->phase = 2;
            }
            if ((PAD_HELD_E08D4 & 4) && (PAD_TRIG_E08D4 & 4)) {
                r5 = BANK0_MOTION(OVL2_GS, a);
                r5->velocity = -r5->velocity;
                BANK0_MOTION(OVL2_GS, a)->phase = 2;
            }
            break;
        case 1:
            break;
        case 2:
            r->offsetX += r->velocity;
            BANK0_MOTION(base, a)->velocity -= 1;
            r2 = BANK0_MOTION(base, a);
            if ((short)r2->velocity < -0x18)
                r2->phase = 3;
            break;
        }
        break;
    }
    case 13: {
        MenuDrawMotion *r;
        MenuDrawMotion *r3;
        Ovl2Gs *base = OVL2_GS;

        r = BANK0_MOTION(base, a);
        switch (r->phase) {
        case 0:
            r->offsetX += r->velocity;
            r = BANK0_MOTION(base, a);
            if ((short)r->velocity < 0)
                r->velocity += 1;
            r3 = BANK0_MOTION(OVL2_GS, a);
            if ((short)r3->velocity == 0)
                r3->phase = 1;
            break;
        case 1:
            break;
        case 2:
            r->offsetX += r->velocity;
            BANK0_MOTION(base, a)->velocity += 1;
            break;
        }
        break;
    }
    case 14: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        Ovl2Gs *base = OVL2_GS;

        r = BANK0_MOTION(base, a);
        switch (r->phase) {
        case 0:
            r->offsetY += r->velocity;
            r2 = BANK0_MOTION(base, a);
            if ((short)r2->velocity > 0)
                r2->velocity -= 1;
            else
                r2->phase = 1;
            break;
        case 1:
            break;
        case 2:
            r->offsetY += r->velocity;
            r2 = BANK0_MOTION(base, a);
            if ((short)r2->velocity >= -0x18)
                r2->velocity -= 1;
            else
                r2->phase = 3;
            break;
        }
        break;
    }
    case 7:
        stepDrawSlot7VerticalMotion(a);
        break;
    case 15: {
        MenuDrawMotion *r;
        MenuDrawMotion *r2;
        int t;
        Ovl2Gs *base = OVL2_GS;

        r = BANK0_MOTION(base, a);
        switch (r->phase) {
        case 0:
            t = base->transitionTick;
            if (t < 0x21) {
                r->offsetY += r->velocity;
                r2 = BANK0_MOTION(base, a);
                if ((short)r2->velocity < 0)
                    r2->velocity += 1;
            } else if (t < 0x24) {
                r->offsetY -= 8;
            } else if (t < 0x26) {
                if (t == 0x24)
                    playGameSample(0x5C);
                BANK0_MOTION(OVL2_GS, a)->offsetY += 4;
            } else {
                r->phase = 1;
            }
            OVL2_GS->transitionTick++;
            break;
        case 1:
            break;
        case 2:
            r->offsetY += r->velocity;
            r2 = BANK0_MOTION(base, a);
            if ((short)r2->offsetY < 0x1E0)
                r2->velocity += 2;
            else
                r2->phase = 3;
            if (OVL2_GS->transitionTick > 0)
                OVL2_GS->transitionTick--;
            break;
        }
        break;
    }
    }
}

#undef BANK0_MOTION
