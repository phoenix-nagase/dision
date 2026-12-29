#include "common.h"
#include "psyq/libetc.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

void drawMenuLine(int x0, int y0, int x1, int y1)
{
    Ovl2Gs *g = OVL2_GS;
    LINE_F2 *p = (LINE_F2 *)g->packetCursor;
    u_long *ot = g->activeOrderingTable + 8;
    volatile int *c;

    g->packetCursor = (int)(p + 1);
    setlen(p, 3);
    p->code = 0x40;
    p->r0 = 0x60;
    p->g0 = 0x60;
    p->b0 = 0x60;
    c = menuGridState;
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y1;
    addPrim(&ot[((short *)c[0xF])[7] + 1], p);
}

void drawMenuTile(int x, int y, int w, int h, u8 abe)
{
    TILE *p = (TILE *)OVL2_GS->packetCursor;
    u_long *ot;

    OVL2_GS->packetCursor = (int)(p + 1);
    ot = OVL2_GS->activeOrderingTable + 8;
    setTile(p);
    setSemiTrans(p, abe);
    p->r0 = 0x60;
    p->g0 = 0x60;
    p->b0 = 0x60;
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = h;
    addPrim(&ot[((s16 *)menuGridState[0xF])[7] + 1], p);
}

void emitMenuGridBlendMode(int abr)
{
    int *base;
    u_long *tbl;
    int *p;
    int *q;
    int z;

    tbl = OVL2_GS->activeOrderingTable;
    base = (int *)menuGridState;
    p = (int *)base[1];
    base[1] = (int)(p + 3);
    z = 0;
    SetDrawMode((DR_MODE *)p, z, z, (abr & 3) << 5, 0);
    q = (int *)menuGridState;
    addPrim(&tbl[((short *)q[15])[7]], p);
}

void drawScriptNoOp(void) {
}

void func_800E11EC(void) {
}

extern short menuGridSeeds[][2];

void seedMenuGrid(int mode, int timer)
{
    short *t;
    short (*list)[2] = menuGridSeeds;
    MenuTimer *c = (MenuTimer *)menuGridState;
    Ovl2Ctx *x = (Ovl2Ctx *)gameDisplayState;
    unsigned short u0, u1;

    c->mode = mode;
    c->timer = timer;
    t = list[x->missionSlot];
    u0 = t[0];
    u1 = t[1];
    /* Seed 59 has word and bit 48. The R3000 masks the bit to 16.
       Host builds must mask the shift count and retain the raw indices. */
    *(u32 *)((char *)c + (t[0] << 2) + 0xF0) |= 1u << t[1];
    c->word = u0;
    c->bit = u1;
}

#define MENU_GRID ((MenuTimer *)menuGridState)

/* PROTO: Idle states return zero. Active paths leave 1 or the selection
   pointer in v0. Both callers end here and return void. */
int updateMenuGridTimer(void)
{
    int t = MENU_GRID->mode;

    if (t == 0 || t == 2) return 0;

    if (t == 1) {
        if (MENU_GRID->timer < 0x78)
            MENU_GRID->timer = MENU_GRID->timer + 1;
        else {
            MENU_GRID->mode = 2;
            startMenuPathSprites();
        }
    }

    if (MENU_GRID->mode == 3) {
        if (MENU_GRID->timer > 0)
            MENU_GRID->timer = MENU_GRID->timer - 1;
        else
            MENU_GRID->mode = 0;
    }

    {
        MenuTimer *p = MENU_GRID;
        if (p->timer >= 0x1F)
            p->prefix.selection->f2 = 1;
        else
            p->prefix.selection->f2 = 0;
    }
}

int expandMenuGrid(void)
{
    int adjacentRow, more, row, col;
    unsigned current, above, below, source, bit;
    volatile int *block = menuGridState;
    volatile int *scratch, *active, *next;

    if (((MenuTimer *)block)->mode != 1)
        return 0;

    scratch = block + 0x1C;
    active = block + 0x3C;
    row = 0;
    adjacentRow = 0; /* FAKE(var): separate neighbour index advances before the scratch cursors */
    next = block + 0x1D;
    /* The two edge neighbours are read and written back unchanged. */
    for (; row < 32; row++, adjacentRow++, scratch++, active++) {
        source = *active;
        above = next[adjacentRow - 2];
        current = *scratch;
        below = next[adjacentRow];
        for (col = 0; col < 32; col++) {
            bit = 1u << col;
            if (source & bit) {
                if (col > 0)
                    current |= 1u << (col - 1);
                if (col < 31)
                    current |= 1u << (col + 1);
                if (row & 1) {
                    if (row < 31)
                        below |= bit;
                    if (row > 0) {
                        if (col == 0)
                            above |= 3;
                        else if (col == 31)
                            above |= 0xC0000000;
                        else
                            above |= (1u << (col - 1)) | bit | (1u << (col + 1));
                    }
                } else {
                    if (row < 31) {
                        if (col == 0)
                            below |= 3;
                        else if (col == 31)
                            below |= 0xC0000000;
                        else
                            below |= (1u << (col - 1)) | bit | (1u << (col + 1));
                    }
                    if (row > 0)
                        above |= 1u << col;
                }
            }
        }
        next[adjacentRow - 2] = above;
        *scratch = current;
        next[adjacentRow] = below;
    }
    scratch = menuGridState + 0x1C;
    active = menuGridState + 0x3C;
    row = 0;
    do {
        *active |= *scratch;
        *scratch = 0;
        row++;
        scratch++;
        active++;
    } while ((more = row < 32));
    return more;
}

extern unsigned int menuGridMasks[32];

void drawMenuGrid(void)
{
    Ovl2Gs *gs;
    POLY_FT4 *cursor, *cell;
    u_long *ot;
    unsigned int mask, active, bit;
    int brightness, i, j, timer;

    cursor = &MENU_GRID->cursor[OVL2_CX->displayBufferIndex];
    /* FAKE(expr): both Y offsets use a short cast to keep the row calculation separate. */
    setXYWH(cursor, (short)MENU_GRID->word * 5 + 150,
        (short)MENU_GRID->bit * 10 + (short)(((short)MENU_GRID->word + 1) % 2 * 5 + 190), 12, 20);
    brightness = abs(64 - OVL2_CX->vsyncTick % 128) * 2;
    cursor->r0 = brightness;
    cursor->g0 = brightness;
    cursor->b0 = brightness;
    gs = OVL2_GS;
    addPrim(&gs->activeOrderingTable[((MenuGridPrefix *)menuGridState)->segment->orderingTableIndex], cursor);

    timer = MENU_GRID->timer;
    cell = MENU_GRID->cells[OVL2_CX->displayBufferIndex];
    ot = gs->activeOrderingTable + ((MenuGridPrefix *)menuGridState)->segment->orderingTableIndex;
    for (i = 0; i < 32; i++) {
        mask = menuGridMasks[i];
        active = MENU_GRID->active[i];
        for (j = 0; j < 32; j++) {
            bit = 1u << j;
            if ((mask & bit) && (active & bit)) {
                setXYWH(cell, i * 5 + 150, j * 10 + (short)((i + 1) % 2 * 5 + 190), 8, 12);
                if (timer > 30) {
                    brightness = 128 - ((timer - 30) * 128) / 90;
                    cell->r0 = brightness;
                    cell->g0 = brightness;
                    cell->b0 = brightness;
                }
                addPrim(ot, cell);
                cell++;
            }
        }
    }
}

#undef MENU_GRID

/* PROTO: keep the result register live for switch scheduling. The caller ignores it. */
int drawMenuChoiceFrame(void)
{
    int tick, i, h;

    tick = getMenuRampValue(2);

    switch (getMenuRampState(2)) {
    case 0:
        break;
    case 1:
    case 3:
        for (i = 0; i < 17 && i <= tick; i++) {
            h = (tick - i) * 7;
            if (h > 0x8C) {
                h = 0x8C;
            }
            drawMenuTile(0xA8, (s16)(0x102 + i * 9), (s16)h, 2, 0);
        }
        h = tick * 75 / 17;
        if (h > 0x4B) {
            h = 0x4B;
        }
        drawMenuTile(0xE8, 0xA0, (s16)h, 2, 0);
        for (i = 0; i < 16 && i <= tick; i++) {
            h = (tick - i) * 242 / 20;
            if (h > 0xF2) {
                h = 0xF2;
            }
            drawMenuLine((s16)(0xE8 + i * 5), 0xA0, (s16)(0xE8 + i * 5), (s16)(h + 0xA0));
        }
        h = tick * 144 / 17;
        if (h > 0x90) {
            h = 0x90;
        }
        drawMenuLine(0xA8, 0x102, 0xA8, (s16)(h + 0x102));
        break;
    case 2:
        for (i = 0; i < 17; i++) {
            drawMenuTile(0xA8, (s16)(0x102 + i * 9), 0x8C, 2, 0);
        }
        drawMenuTile(0xE8, 0xA0, 0x4B, 2, 0);
        for (i = 0; i < 16; i++) {
            drawMenuLine((s16)(0xE8 + i * 5), 0xA0, (s16)(0xE8 + i * 5), 0x192);
        }
        drawMenuLine(0xA8, 0x102, 0xA8, 0x192);
        break;
    }
}

void drawMenuChoicePointers(void)
{
    POLY_F4 *q;
    u_long *ot;
    int i;
    int a;
    int b;
    int bx;
    int by;
    int cx;
    int cy;

    ot = OVL2_GS->activeOrderingTable;
    for (i = 0; i < 4; i++) {
        if (i == OVL2_GS->menuChoice) {
            if ((unsigned short)OVL2_GS->pointerAngularSpeeds[i] < 0x80) {
                OVL2_GS->pointerAngularSpeeds[i]++;
            }
        } else {
            if (OVL2_GS->pointerAngularSpeeds[i] > 0) {
                OVL2_GS->pointerAngularSpeeds[i]--;
            }
            if (OVL2_GS->pointerAngularSpeeds[i] == 5) {
                OVL2_GS->pointerAngles[i] -= 0x20;
            }
            if (OVL2_GS->pointerAngularSpeeds[i] < 5) {
                OVL2_GS->pointerAngularSpeeds[i] = 0;
            }
        }
        OVL2_GS->pointerAngles[i] += OVL2_GS->pointerAngularSpeeds[i];
        q = (POLY_F4 *)menuGridState[1];
        menuGridState[1] = (int)(q + 1);
        setlen(q, 5);
        setcode(q, 0x28);
        q->r0 = 0;
        q->g0 = 0;
        q->b0 = 0;
        a = OVL2_GS->pointerAngles[i];
        bx = OVL2_GS->pointerOrigins[i].x;
        by = OVL2_GS->pointerOrigins[i].y;
        b = a - 0x80;
        cx = OVL2_GS->records[0][1].offsetX;
        cy = (short)OVL2_GS->records[0][1].offsetY;
        q->x0 = rcos(b) * 0x16 / 4096 + bx + cx;
        q->y0 = rsin(b) * 0x28 / 4096 + by + cy;
        a += 0x80;
        q->x1 = rcos(a) * 0x16 / 4096 + bx + cx;
        q->y1 = rsin(a) * 0x28 / 4096 + by + cy;
        q->x2 = rcos(b) * 0x12 / 4096 + bx + cx;
        q->y2 = rsin(b) * 0x1D / 4096 + by + cy;
        q->x3 = rcos(a) * 0x12 / 4096 + bx + cx;
        q->y3 = rsin(a) * 0x1D / 4096 + by + cy;
        addPrim(&ot[((short *)menuGridState[0xF])[7]], q);
    }
}

void func_800E1F04(void) {
}

void func_800E1F0C(void) {
}

void func_800E1F14(void) {
}

void func_800E1F1C(void) {
}

void func_800E1F24(void) {
}

void func_800E1F2C(void) {
}

void func_800E1F34(void) {
}

void func_800E1F3C(void) {
}

void func_800E1F44(void) {
}

void func_800E1F4C(void) {
}

void drawBank0Slot12NoOp(void) {
}

void func_800E1F5C(void) {
}

void func_800E1F64(void) {
}

void drawBank0Slot15NoOp(void) {
}

void func_800E1F74(void) {
}

void func_800E1F7C(void) {
}

void drawBank1Slot0NoOp(void) {
}

void drawBank1Slot4NoOp(void) {
}

extern const char accountSlotLevelLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_grid", accountSlotLevelLabel);
extern const char accountSlotTimeLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_grid", accountSlotTimeLabel);
extern const char accountSlotUnitLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_grid", accountSlotUnitLabel);
extern const char accountSlotControlLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_grid", accountSlotControlLabel);
extern const char accountSlotNoDataLabel[];
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_grid", accountSlotNoDataLabel);


void drawAccountSaveSlotDetails(int a, int b)
{
    unsigned char s1;

    selectOverlayFont(4);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 10, 20);
    setOverlayTextTweenTime(getMenuRampValue(15));
    setOverlayTextColor(0x80, 0x80, 0x80);
    selectOverlayFont(3);
    s1 = b;
    if (isAccountSaveSlotOccupied(a & 0xFF, s1)) {
        setOverlayTextPosition(0x60, 0x11C);
        printOverlayQuadText(saveMissionLabel(s1));
        setOverlayTextPosition(0x60, 0x135);
        printOverlayQuadText(accountSlotLevelLabel);
        setOverlayTextPosition(0x8E, 0x135);
        printOverlayQuadText(saveDifficultyLabel(s1));
        setOverlayTextPosition(0x60, 0x145);
        printOverlayQuadText(accountSlotTimeLabel);
        setOverlayTextPosition(0x8E, 0x145);
        printOverlayQuadText(formatMenuSaveTime(s1));
        setOverlayTextPosition(0x60, 0x155);
        printOverlayQuadText(accountSlotUnitLabel);
        setOverlayTextPosition(0x8E, 0x155);
        printOverlayQuadText(saveFactionLabel(s1));
        setOverlayTextPosition(0x60, 0x165);
        printOverlayQuadText(accountSlotControlLabel);
        setOverlayTextPosition(0x8E, 0x165);
        printOverlayQuadText(shortDifficultyLabel(s1));
    } else {
        setOverlayTextPosition(0x8C, 0x141);
        printOverlayQuadText(accountSlotNoDataLabel);
    }
}

void drawMenuGridScanEffect(void)
{
    int i;
    int x;
    int r;
    MenuDrawMotion *rec;

    emitMenuGridBlendMode(0);
    drawMenuTile((short)((u16)OVL2_GS->records[0][1].offsetX + 0xE),
                  (short)(menuGridState[0x18] % 156 + (OVL2_GS->records[0][1].offsetY + 0xFC)),
                  0x80, 4, 1);
    emitMenuGridBlendMode(3);
    menuGridState[0x18] += 1;
    for (i = 0; i < 0x14; i++) {
        r = func_800ADD48();
        rec = OVL2_GS->records[0];
        x = (short)((u16)rec[1].offsetX + (unsigned)(r % 128 + 14));
        drawMenuTile(x, (short)(OVL2_GS->records[0][1].offsetY + func_800ADD48() % 156 + 0xFC), 1, 2, 1);
    }
    emitMenuGridBlendMode(2);
    expandMenuGrid();
    drawMenuGrid();
    updateMenuGridTimer();
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(GameDisplayState, input.flags) == 0x120, "pad effect flags");
_Static_assert(__builtin_offsetof(GameDisplayState, inputPanelEnabled) == 0x39C, "input panel setting");
_Static_assert(__builtin_offsetof(GameDisplayState, radarMapDisabled) == 0x95A, "radar map setting");
_Static_assert(__builtin_offsetof(MenuDrawSelection, view.options.highlight) == 0x32, "option highlight");
_Static_assert(__builtin_offsetof(MenuDrawSelection, view.options.row) == 0x37, "option row");
_Static_assert(sizeof(MenuDrawSelection) == 0x40, "draw selection bytes");
_Static_assert(__builtin_offsetof(Ovl2Gs, pointerOrigins) == 0x184, "choice pointer positions");
_Static_assert(__builtin_offsetof(Ovl2Gs, pointerAngles) == 0x194, "choice pointer angles");
_Static_assert(__builtin_offsetof(Ovl2Gs, pointerAngularSpeeds) == 0x19C, "choice pointer speeds");
_Static_assert(__builtin_offsetof(Ovl2Gs, transitionTick) == 0x1A4, "shared motion counter");
_Static_assert(__builtin_offsetof(Ovl2Gs, scripts) == 0x160, "script banks");
_Static_assert(__builtin_offsetof(Ovl2Gs, records) == 0x16C, "slot records");
_Static_assert(__builtin_offsetof(Ovl2Gs, activeSlots) == 0x178, "active masks");
_Static_assert(sizeof(MenuDrawMotion) == 12, "slot stride");
_Static_assert(__builtin_offsetof(MenuDrawMotion, offsetX) == 4, "slot x");
_Static_assert(__builtin_offsetof(MenuDrawMotion, offsetY) == 6, "slot y");
_Static_assert(__builtin_offsetof(MenuGridPrefix, segment) == 0x3C, "current segment");
_Static_assert(sizeof(MenuDrawSegment) == 16, "segment operand");
_Static_assert(sizeof(Ovl2PrimSrcG) == 20, "tile and line operand");
_Static_assert(sizeof(Ovl2SprSrcG) == 28, "sprite operand");
#endif

/* Command handlers advance past their own variable-length operands. */
typedef void *(*Ovl2CommandHandler)(void *, u_long *, MenuDrawMotion *);
Ovl2CommandHandler ovl2Commands[7] = {
    emitDrawScriptTile, emitDrawScriptSprite, emitDrawModeCommand, emitDrawScriptScaledQuad,
    skipDrawScriptOperand16, selectDrawScriptSegment, emitDrawScriptLine
};

extern void (**ovl2Completions[])(void);

void runDrawScript(int slot, int bank)
{
    int *pc = OVL2_GS->scripts[bank][slot];
    u_long *ot = OVL2_GS->activeOrderingTable;

    if (bank == 0)
        stepBank0DrawSlotMotion(slot);
    while (*pc != -1) {
        pc = ovl2Commands[*pc](pc + 1, ot, &OVL2_GS->records[bank][slot]);
    }
    ovl2Completions[bank][slot]();
}

void runActiveDrawScripts(void)
{
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x20; j++) {
            u32 v = OVL2_GS->activeSlots[i];
            u32 m = 1u << j;
            if ((v & m) != 0) {
                runDrawScript(j, i);
            }
        }
    }
}

int emitMenuDrawScripts(int cursor)
{
    int *q;
    int *p = (int *)cursor;

    drawScriptCursor = (Ovl2Cur *)0x1F800000;
    VSync(1);
    *(int *)((char *)menuGridState + 4) = (int)p + 0xC;
    SetDrawMode((DR_MODE *)p, 0, 0, 0, 0);
    addPrim(OVL2_GS->activeOrderingTable, p);
    runActiveDrawScripts();
    q = *(int **)((char *)menuGridState + 4);
    *(int *)((char *)menuGridState + 4) = (int)q + 0xC;
    SetDrawMode((DR_MODE *)q, 0, 0, 0, 0);
    addPrim(OVL2_GS->activeOrderingTable, q);
    stepMenuRamps();
    return *(int *)((char *)menuGridState + 4);
}
