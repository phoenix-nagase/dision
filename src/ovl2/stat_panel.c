#include "ovl2/results_menu.h"

int computeStatPanelUnlockMask(void)
{
    int mask;
    int i;
    int m;
    int v;

    mask = 0xF;
    for (i = 1; i < 0x38; i++) {
        if (i == 0x13 || i == 0x31 || i == 0x36)
            continue;
        v = ((unsigned char *)gameDisplayState)[i + 0xC1C];
        m = 5;
        if (v)
            m = v;
        v = ((unsigned char *)gameDisplayState)[i + 0xC58];
        if (v && v < m)
            m = v;
        v = ((unsigned char *)gameDisplayState)[i + 0xC94];
        if (v && v < m)
            m = v;
        if (m == 5)
            return 0;
        if (m >= 2)
            mask &= ~8;
        if (m >= 3)
            mask &= ~4;
        if (m >= 4)
            mask &= ~2;
    }
    return mask;
}

extern void uploadMenuTimsAndPreparePaletteFade(int, int, int); /* PROTO: this caller supplies a1 and a2, but the callee reads only a0. */

int stepStatPanelPreviewLoad(int a)
{
    int s;
    int *e;

    if (getMenuRampState(2) != 0) {
        if (a == 1)
            return 0;
    }
    if (OVL2_GS->loadStep != 3) {
        if (OVL2_GS->loadStep == 0) {
            *(Ovl2Blk24 *)OVL2_MN->statsCopy = *(Ovl2Blk24 *)OVL2_MN->shownStats;
            OVL2_MN->statsCopyPendingUse = 1;
        }
        OVL2_MN->shownStats = (int)OVL2_MN + 0x124;
        menuLoadSteps[OVL2_GS->loadStep](1);
        return 0;
    }

    s = getStageEntryResourceIndex(OVL2_CX->missionSlot, OVL2_GS->stageEntryIndex, OVL2_GS->stageGroup);
    e = (int *)relocateOffsetList(((s32 **)OVL2_GS->previewResources)[s]);
    uploadMenuTimsAndPreparePaletteFade(e[0], OVL2_GS->paletteTo, OVL2_GS->paletteFrom);
    decodeUlz((void *)e[1], (void *)OVL2_MN->previewBuffer);
    stageScene->nearModels[8] = OVL2_MN->previewBuffer;
    relocateOffsets(stageScene->nearModels[8], (int *)(stageScene->nearModels[8] + 4), 6);
    sceneObjectSlots[0]->flags = 0;
    sceneObjectSlots[2]->flags |= 0x1C000;
    setMenuRamp(2, 1, 0, 0x19);
    setMenuRamp(8, 1, 0, 0x19);
    if (OVL2_MN->statsCopyPendingUse != 0) {
        OVL2_MN->shownStats = OVL2_MN->previousStats = (int)OVL2_MN + 0x124;
        OVL2_MN->statsCopyPendingUse = 0;
    } else
        OVL2_MN->previousStats = OVL2_MN->shownStats;
    OVL2_MN->shownStats = OVL2_GS->statRecords + (s * 3 << 3);
    return 1;
}

int drawStatPanelPreview(void)
{
    if (getMenuRampState(2) == 0)
        return 0;
    setPreviewPoseAndProjectionOffset(2);
    drawPreviewScene(1);
    return 1;
}

/* One 5-bit channel of a 15-bit colour, read as a signed halfword. */
#define CH(c, n) (((short)(c) >> (n)) & 0x1F)

/* Blend the source palette towards the target by t / 25 and queue
 * one 16-colour upload per row. */
void emitScenePaletteFade(int t)
{
    u16 buf[0x100];
    RECT rect;
    int i;
    int j;

    for (j = 0; j < OVL2_GS->paletteRect.h << 4; j++) {
        u16 from = ((u16 *)OVL2_GS->paletteFrom)[j];
        u16 to = ((u16 *)OVL2_GS->paletteTo)[j];
        int r = from & 0x1F;
        int g = CH(from, 5);
        int b = CH(from, 10);

        r += ((to & 0x1F) - r) * t / 25;
        g += (CH(to, 5) - g) * t / 25;
        b += (CH(to, 10) - b) * t / 25;
        buf[j] = r | (g << 5) | (b << 10);
    }
    rect = OVL2_GS->paletteRect;
    rect.h = 1;
    for (i = 0; i < OVL2_GS->paletteRect.h; i++) {
        DR_LOAD *load = (DR_LOAD *)stageScene->packetCursor;

        stageScene->packetCursor = (int)(load + 1);
        rect.y = OVL2_GS->paletteRect.y + i;
        SetDrawLoad(load, &rect);
        for (j = 0; j < 8; j++) {
            load->p[j] = *(u_long *)&buf[i * 16 + j * 2];
        }
        addPrim(stageScene->activeOrderingTable, load);
    }
}

extern void printZeroFilledOverlayQuadText(char *fmt, ...);
extern DVECTOR statChartAxes[6];

/* A status record the menu block points to at 8 (shown) and 0xC (previous). */
typedef struct {
    u8 f0;
    u8 topRating, upperLeftRating, lowerRightRating, upperRightRating, lowerLeftRating;
    s16 secondRowHundredths, firstRowHundredths, thirdRowHundredths;
    int fourthRowValue;
    s16 fifthRowValue;
    u8 selection5Base, selection6Value, f14;
} Ovl2Stat;

#define OT_F7EA4 (OVL2_GS->activeOrderingTable)
#define PT_F7EA4(k, v, n) \
    pts[k].vx = (s16)(v) * statChartAxes[n].vx / 375 + 0xEC; \
    pts[k].vy = (s16)(v) * statChartAxes[n].vy / 375 + 0x134
#define TRI_F7EA4(a, b) \
    g->x0 = pts[0].vx + off; \
    g->y0 = pts[0].vy; \
    g->x1 = pts[a].vx + off; \
    g->y1 = pts[a].vy; \
    g->x2 = pts[b].vx + off; \
    g->y2 = pts[b].vy; \
    p = (int)emitMenuGouraudTriangle(g, (POLY_G3 *)p, OT_F7EA4)

int drawStatChart(int p)
{
    Ovl2Stat cur;
    SVECTOR pts[6];
    Ovl2PrimSrc2 line;
    Ovl2PolySrcG3 tri;
    Ovl2Stat *a;
    Ovl2Stat *b;
    int v1, v2, v3, v4, v5;
    int h6, h8, hA, wC, h10;
    int off;
    int t;
    int i;
    Ovl2PrimSrc2 *l;
    Ovl2PolySrcG3 *g;
    int d;
    int r;

    if (OVL2_MN->chartFlags == 0)
        return p;
    a = (Ovl2Stat *)OVL2_MN->shownStats;
    b = (Ovl2Stat *)OVL2_MN->previousStats;
    off = getMenuRampValue(6);
    if (off > 20)
        off = 20;
    off = (20 - off) * (20 - off) * 325 / 400;
    if (getMenuRampState(2) == 1) {
        cur.f0 = a->f0;
        cur.selection5Base = a->selection5Base;
        cur.selection6Value = a->selection6Value;
        cur.f14 = a->f14;
        t = getMenuRampValue(2);
        v1 = b->topRating * 25 + (a->topRating - b->topRating) * t;
        v2 = b->upperLeftRating * 25 + (a->upperLeftRating - b->upperLeftRating) * t;
        v3 = b->lowerRightRating * 25 + (a->lowerRightRating - b->lowerRightRating) * t;
        v4 = b->upperRightRating * 25 + (a->upperRightRating - b->upperRightRating) * t;
        v5 = b->lowerLeftRating * 25 + (a->lowerLeftRating - b->lowerLeftRating) * t;
        h6 = b->secondRowHundredths + (a->secondRowHundredths - b->secondRowHundredths) * t / 25;
        h8 = b->firstRowHundredths + (a->firstRowHundredths - b->firstRowHundredths) * t / 25;
        hA = b->thirdRowHundredths + (a->thirdRowHundredths - b->thirdRowHundredths) * t / 25;
        wC = b->fourthRowValue + (a->fourthRowValue - b->fourthRowValue) * t / 25;
        h10 = b->fifthRowValue + (a->fifthRowValue - b->fifthRowValue) * t / 25;
    } else {
        h6 = a->secondRowHundredths;
        h8 = a->firstRowHundredths;
        hA = a->thirdRowHundredths;
        wC = a->fourthRowValue;
        h10 = a->fifthRowValue;
        v1 = a->topRating * 25;
        v2 = a->upperLeftRating * 25;
        v3 = a->lowerRightRating * 25;
        v4 = a->upperRightRating * 25;
        v5 = a->lowerLeftRating * 25;
    }
    pts[0].vx = statChartAxes[0].vx + 0xEC;
    pts[0].vy = statChartAxes[0].vy + 0x134;
    PT_F7EA4(1, v1, 1);
    PT_F7EA4(2, v2, 2);
    PT_F7EA4(3, v3, 4);
    PT_F7EA4(4, v4, 5);
    PT_F7EA4(5, v5, 3);
    l = &line;
    for (i = 1; i < 6; i++) {
        l->r = 0x40;
        l->g = 0x40;
        l->b = 0x40;
        l->abe = 0;
        l->x0 = statChartAxes[0].vx + (short)(off + 0xEC);
        l->y0 = statChartAxes[0].vy + 0x134;
        l->x1 = statChartAxes[i].vx + (short)(off + 0xEC);
        l->y1 = statChartAxes[i].vy + 0x134;
        p = (int)emitMenuLinePair(l, (LINE_F2 *)p, OT_F7EA4);
    }
    for (i = 0; i < 5; i++) {
        l->x0 = statChartAxes[i + 1].vx + (short)(off + 0xEC);
        l->y0 = statChartAxes[i + 1].vy + 0x134;
        l->x1 = statChartAxes[(i + 1) % 5 + 1].vx + (short)(off + 0xEC);
        l->y1 = statChartAxes[(i + 1) % 5 + 1].vy + 0x134;
        p = (int)emitMenuLinePair(l, (LINE_F2 *)p, OT_F7EA4);
    }
    if (OVL2_MN->chartFlags & 2) {
        g = &tri;
        g->r0 = 0xCF;
        g->g0 = 0x8B;
        g->b0 = 0x17;
        g->r1 = 0xCF;
        g->g1 = 0x8B;
        g->b1 = 0x17;
        g->r2 = 0xCF;
        g->g2 = 0x8B;
        g->b2 = 0x17;
        g->abe = 0;
        TRI_F7EA4(1, 2);
        TRI_F7EA4(2, 5);
        TRI_F7EA4(5, 3);
        TRI_F7EA4(3, 4);
        TRI_F7EA4(4, 1);
    }
    if (OVL2_MN->chartFlags & 1) {
        d = getMenuRampValue(1);
        off = (25 - d) * (25 - d) * -325 / 625;
        selectOverlayFont(7);
        setOverlayTextBlend(-1);
        configureOverlayTextTween(1, 0, 1);
        setOverlayTextTweenTime(1);
        if (getDrawSelectionByte(1) == 1)
            setOverlayTextColor(0xE1, 0x5F, 0xA);
        else if (getDrawSelectionByte(1) == 0)
            setOverlayTextColor(0xE5, 0xE5, 0xD5);
        setOverlayTextPosition(off + 0x46, 0x102);
        printOverlayQuadText("%2d@", h8 / 100);
        setOverlayTextPosition(off + 0x5B, 0x102);
        printZeroFilledOverlayQuadText("%2d", h8 % 100);
        setOverlayTextPosition(off + 0x46, 0x10D);
        printOverlayQuadText("%2d@", h6 / 100);
        setOverlayTextPosition(off + 0x5B, 0x10D);
        printZeroFilledOverlayQuadText("%2d", h6 % 100);
        setOverlayTextPosition(off + 0x46, 0x118);
        printOverlayQuadText("%2d@", hA / 100);
        setOverlayTextPosition(off + 0x5B, 0x118);
        printZeroFilledOverlayQuadText("%2d", hA % 100);
        setOverlayTextPosition(off + 0x46, 0x123);
        printOverlayQuadText("%5d\n", wC);
        setOverlayTextPosition(off + 0x3C, 0x12E);
        printOverlayQuadText("%5d\n", h10);
    }
    r = getDrawSelectionByte(1);
    setDrawSelectionByte(6, a->selection6Value);
    setDrawSelectionByte(1, 1);
    setDrawSelectionByte(5, a->selection5Base + r * 3);
    return p;
}

/* The two pick lists in the menu record's padding: for each, the shown and
 * the wanted entry, and the entry count. */
typedef struct {
    short panelStep;
    char pad2[0x12];
    u8 shownA, shownB;
    u8 wantA, wantB;
    SPRT spritesA[2][2];
    SPRT spritesB[2][2];
    DR_MODE modes[2];
    char padD0[0x48];
    u8 side;
    u8 selectedOptionId;
    u8 countA, countB;
} Ovl2Pick;
#define PICK ((Ovl2Pick *)menuPicker)

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2Pick, spritesA) == 0x18, "first sprite bank");
_Static_assert(__builtin_offsetof(Ovl2Pick, spritesB) == 0x68, "second sprite bank");
_Static_assert(__builtin_offsetof(Ovl2Pick, modes) == 0xB8, "pick draw modes");
_Static_assert(__builtin_offsetof(Ovl2Pick, side) == 0x118, "pick side");
#endif

void initLoadoutCardSprites(void)
{
    int i;
    int j;
    SPRT *p;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = &PICK->spritesA[i][j];
            setSprt(p);
            setSemiTrans(p, 1);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->w = 0x30;
            p->h = 0x58;
            p->clut = 0xA18;

            p = &PICK->spritesB[i][j];
            setSprt(p);
            setSemiTrans(p, 1);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->w = 0x30;
            p->h = 0x58;
            p->clut = 0xA58;

            SetDrawMode(&PICK->modes[i], 0, 0, 0x4C, 0);
        }
    }
}

/* Step of the two pick lists: settle a finished scroll, switch sides, start
 * a scroll up or down, then light the arrows. */
void updateLoadoutCardSelection(void)
{
    int a;
    int b;
    int arrows;

    a = getMenuRampState(9);
    b = getMenuRampState(10);
    if (a == 0 || a == 2) {
        PICK->shownA = PICK->wantA;
    }
    if (b == 0 || b == 2) {
        PICK->shownB = PICK->wantB;
    }
    if (a == 2) {
        setMenuRamp(9, 0, 0, 0);
    }
    if (b == 2) {
        setMenuRamp(10, 0, 0, 0);
    }
    if (a != 0) {
        return;
    }
    if (b != 0) {
        return;
    }
    if (OVL2_CX->pressed & 3) {
        PICK->side = 1 - PICK->side;
    }
    setDrawSelectionByte(9, 0);
    setDrawSelectionByte(8, 0);
    setDrawSelectionByte(0xB, 0);
    setDrawSelectionByte(0xA, 0);
    if (PICK->panelStep != 5) {
        if (OVL2_CX->pressedOrRepeat & 8) {
            if (PICK->side == 0 && PICK->shownA < PICK->countA - 1) {
                PICK->wantA = PICK->shownA + 1;
                setMenuRamp(9, 3, 10, 10);
                setDrawSelectionByte(9, 1);
                playGameSample(0x3D);
            }
            if (PICK->side == 1 && PICK->shownB < PICK->countB - 1) {
                PICK->wantB = PICK->shownB + 1;
                setMenuRamp(10, 3, 10, 10);
                setDrawSelectionByte(0xB, 1);
                playGameSample(0x3D);
            }
        } else if (OVL2_CX->pressedOrRepeat & 4) {
            if (PICK->side == 0 && PICK->shownA != 0) {
                PICK->wantA = PICK->shownA - 1;
                setMenuRamp(9, 1, 0, 10);
                setDrawSelectionByte(8, 1);
                playGameSample(0x3D);
            }
            if (PICK->side == 1 && PICK->shownB != 0) {
                PICK->wantB = PICK->shownB - 1;
                setMenuRamp(10, 1, 0, 10);
                setDrawSelectionByte(0xA, 1);
                playGameSample(0x3D);
            }
        }
    }
    arrows = (PICK->shownA < PICK->countA - 1) << 1;
    if (PICK->shownA != 0) {
        arrows |= 1;
    }
    setDrawSelectionByte(7, arrows);
    arrows = (PICK->shownB < PICK->countB - 1) << 1;
    if (PICK->shownB != 0) {
        arrows |= 1;
    }
    setDrawSelectionByte(0xE, arrows);
    setDrawSelectionByte(0xF, PICK->side);
    if (PICK->side == 0) {
        PICK->selectedOptionId = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, PICK->wantA);
    } else if (PICK->side == 1) {
        PICK->selectedOptionId = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 2, PICK->wantB);
    }
}

extern u8 cardPanelStats[16][4];

#define DRAW_PICK_CARD(dst, card, palette, slide, left, top, uOffset) \
    { \
        (dst) = (SPRT *)p; \
        p += sizeof(SPRT); \
        setSprt(dst); \
        setSemiTrans(dst, 1); \
        ((SPRT *)(dst))->r0 = 0x80; \
        ((SPRT *)(dst))->g0 = 0x80; \
        ((SPRT *)(dst))->b0 = 0x80; \
        ((SPRT *)(dst))->w = 0x30; \
        ((SPRT *)(dst))->h = 0x58; \
        ((SPRT *)(dst))->clut = ((((palette) >> 3) + 0x18) << 6) | 0x1B; \
        ((SPRT *)(dst))->x0 = (slide) * 0x30 / 10 + (short)(offset + (left)); \
        ((SPRT *)(dst))->y0 = (top); \
        ((SPRT *)(dst))->u0 = ((card) % 4) * 0x30 + (uOffset); \
        ((SPRT *)(dst))->v0 = ((card) / 4 % 2) * 0x58 + 10; \
        addPrim((u_long *)(ot + 4), dst); \
    }

int drawPickCards(int p, int ot)
{
    int slideA, slideB, stateB;
    u8 shownA, shownB, wantA, wantB;
    int stateA, slide, state;
    int offset, barX;
    void *d;
    DR_MODE *m;
    u8 *stats;
    short x;

    /* Ramp 8 starts at zero. The panel sets 1 or 3 and stepMenuRamps
       changes these to 2 or 0. Only lookups occur between the two reads.
       Other states would leave the offset in s5 unchanged. */
    if (getMenuRampState(8) == 0)
        return p;
    shownA = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, PICK->shownA);
    shownB = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 2, PICK->shownB);
    wantA = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, PICK->wantA);
    wantB = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 2, PICK->wantB);
    slideA = getMenuRampValue(9);
    slideB = getMenuRampValue(10);
    stateA = getMenuRampState(9);
    stateB = getMenuRampState(10);
    slide = getMenuRampValue(8);
    state = getMenuRampState(8);
    {
        RECT full = { 0, 0, 0x140, 0x1E0 };
        RECT clip;
        Ovl2PrimSrc2 bar;

        d = (DR_AREA *)p;
        p += sizeof(DR_AREA);
        SetDrawArea((DR_AREA *)d, (RECT *)&full);
        addPrim((u_long *)(ot + 4), d);

        if (state == 1)
            offset = (25 - slide) * 325 * (25 - slide) / 625;
        else if (state == 2)
            offset = 0;
        else if (state == 3)
            offset = (25 - slide) * 325 * (25 - slide) / 625;
        if (stateA != 3) {
            DRAW_PICK_CARD(d, shownA, wantA, slideA, 0xEA, 0x44, 0);
            DRAW_PICK_CARD(d, wantA, wantA, slideA, 0xBA, 0x44, 0);
        } else {
            DRAW_PICK_CARD(d, wantA, wantA, slideA, 0xEA, 0x44, 0);
            DRAW_PICK_CARD(d, shownA, wantA, slideA, 0xBA, 0x44, 0);
        }
        d = (DR_AREA *)p;
        p += sizeof(DR_AREA);
        x = offset + 0xEA;
        clip.x = x;
        clip.y = 0x44;
        clip.w = 0x30;
        clip.h = 0x58;
        if (x + clip.w >= 0x140)
            clip.w = 0x140 - x;
        if (x < 0x140) {
            SetDrawArea((DR_AREA *)d, (RECT *)&clip);
            addPrim((u_long *)(ot + 4), d);
        }
        if (stateB != 3) {
            SPRT *t;

            DRAW_PICK_CARD(t, shownB, shownB, slideB, 0xEA, 0xB8, 0);
            DRAW_PICK_CARD(t, wantB, wantB, slideB, 0xBA, 0xB8, 0);
        } else {
            SPRT *t;

            DRAW_PICK_CARD(t, wantB, wantB, slideB, 0xEA, 0xB8, offset);
            DRAW_PICK_CARD(t, shownB, shownB, slideB, 0xBA, 0xB8, offset);
        }
        d = (DR_AREA *)p;
        p += sizeof(DR_AREA);
        clip.x = offset + 0xEA;
        clip.y = 0xB8;
        clip.w = 0x30;
        clip.h = 0x58;
        if (clip.x + clip.w >= 0x140)
            clip.w = 0x140 - clip.x;
        if (clip.x < 0x140) {
            SetDrawArea((DR_AREA *)d, (RECT *)&clip);
            addPrim((u_long *)(ot + 4), d);
        }
        m = (DR_MODE *)p;
        p += sizeof(DR_MODE);
        SetDrawMode(m, 0, 0, 0x4C, 0);
        addPrim((u_long *)(ot + 4), m);
        barX = offset + 0x10A;
        stats = cardPanelStats[PICK->selectedOptionId];
        bar.r = 0xE5;
        bar.g = 0xE5;
        bar.b = 0xD5;
        bar.abe = 0;
        bar.x0 = barX;
        bar.y0 = 0x13A;
        bar.x1 = stats[0] * 0x26 / 0xF;
        bar.y1 = 8;
        stageScene->packetCursor = (int)emitMenuTile(&bar, (TILE *)stageScene->packetCursor, (u_long *)(ot + 4));
        bar.x0 = barX;
        bar.y0 = 0x14D;
        bar.x1 = stats[1] * 0x26 / 0xF;
        bar.y1 = 8;
        stageScene->packetCursor = (int)emitMenuTile(&bar, (TILE *)stageScene->packetCursor, (u_long *)(ot + 4));
        bar.x0 = barX;
        bar.y0 = 0x160;
        bar.x1 = stats[2] * 0x26 / 0xF;
        bar.y1 = 8;
        stageScene->packetCursor = (int)emitMenuTile(&bar, (TILE *)stageScene->packetCursor, (u_long *)(ot + 4));
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0xC] = stats[3];
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0xD] = PICK->selectedOptionId;
    }
    return p;
}

#undef DRAW_PICK_CARD

void commitStatPanelLoadout(void)
{
    int r;

    r = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0, ((u8 *)menuPicker)[0x14]);
    switch (r) {
    case 0:
        gameDisplayState[0x3A9] = 1;
        break;
    case 1:
        gameDisplayState[0x3A9] = 2;
        break;
    case 2:
        gameDisplayState[0x3A9] = 3;
        break;
    case 3:
        gameDisplayState[0x3A9] = 4;
        break;
    case 4:
        gameDisplayState[0x3A9] = 5;
        break;
    case 5:
        gameDisplayState[0x3A9] = 6;
        break;
    }
    r = getStageOptionId(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 1, ((u8 *)menuPicker)[0x15]);
    switch (r) {
    case 0:
        gameDisplayState[0x3AA] = 0;
        gameDisplayState[0x3AB] = 0;
        break;
    case 1:
        gameDisplayState[0x3AA] = 1;
        gameDisplayState[0x3AB] = 1;
        break;
    case 2:
        gameDisplayState[0x3AA] = 2;
        gameDisplayState[0x3AB] = 2;
        break;
    case 3:
        gameDisplayState[0x3AA] = 1;
        gameDisplayState[0x3AB] = 3;
        break;
    case 4:
        gameDisplayState[0x3AA] = 4;
        gameDisplayState[0x3AB] = 4;
        break;
    case 5:
        gameDisplayState[0x3AA] = 10;
        gameDisplayState[0x3AB] = 10;
        break;
    case 6:
        gameDisplayState[0x3AA] = 7;
        gameDisplayState[0x3AB] = 7;
        break;
    case 7:
        gameDisplayState[0x3AA] = 1;
        gameDisplayState[0x3AB] = 5;
        break;
    case 8:
        gameDisplayState[0x3AA] = 6;
        gameDisplayState[0x3AB] = 6;
        break;
    }
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText00);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText04);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText05);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText06);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText07);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText08);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText09);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText10);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText11);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText12);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText13);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText14);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText15);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText16);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText17);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText18);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText19);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText20);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText21);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText22);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText23);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText24);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText25);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText26);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText27);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText28);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText29);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText30);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText31);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText32);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText33);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText34);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText35);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText36);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText37);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText38);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText39);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText40);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText41);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText42);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText43);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText44);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText45);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText46);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText47);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText48);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText49);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText50);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText51);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText52);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText53);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText54);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText55);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText56);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText57);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText58);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText59);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText60);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText61);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", statPanelText62);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/stat_panel", modelIdLabel);

void drawStatPanelLines(void)
{
    TILE *p;
    int i;

    p = (TILE *)OVL2_GS->packetCursor;
    p->x0 = 0;
    p->w = 0x84;
    p->h = 0x13E;
    p->y0 = 0x1D;
    setlen(p, 3);
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->code = 0x60;
    setaddr(p, getaddr(OVL2_GS->activeOrderingTable));
    setaddr(OVL2_GS->activeOrderingTable, p);
    OVL2_GS->packetCursor = (int)(p + 1);
    i = OVL2_GS->pageIds[OVL2_GS->stageEntryIndex];
    if (i <= 0) i = 1;
    if (i >= 0x25) i = 0x24;
    selectOverlayFont(7);
    setOverlayTextColor(0, 0x80, 0);
    setOverlayTextPosition(0xC, 0x40);
    drawOverlayString(modelIdLabel);
    setOverlayTextPosition(0xC, 0x60);
    drawOverlayString(statPanelLines[i][0]);
    setOverlayTextPosition(0xC, 0x70);
    drawOverlayString(statPanelLines[i][1]);
    setOverlayTextPosition(0xC, 0x90);
    drawOverlayString(statPanelLines[i][2]);
}

void beginStatPanelBrowsing(void)
{
    long *p = (long *)menuPicker;
    ((Ovl2Menu *)p)->transitionChoice = 0;
    ((Ovl2Menu *)p)->panelStep = 1;
    setDrawSelectionByte(4, 0);
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
}

#define GSW(off) (menuGraphics[(off) / 4])
#define SND_F9EC8() (playGameSample(0x3D), setMenuRamp(2, 3, -1, -1), setMenuRamp(8, 3, -1, -1))

void handleStatPanelBrowseInput(void)
{
    int ok;
    int r;

    if ((OVL2_CX->menuModeFlags & 0x10) && OVL2_GS->loadStep != 3) {
        OVL2_CX->pressedOrRepeat &= ~0x3C;
        OVL2_CX->pressed &= ~0x3C;
    }
    setDrawSelectionByte(1, 0);
    if (OVL2_CX->menuModeFlags & 0x10) {
        if (OVL2_CX->missionSlot == 0x2A) {
            setDrawSelectionByte(3, 2);
            setDrawSelectionByte(2, 2);
        } else {
            if (OVL2_CX->held & 4)
                setDrawSelectionByte(2, 1);
            else
                setDrawSelectionByte(2, 0);
            if (OVL2_CX->held & 8)
                setDrawSelectionByte(3, 1);
            else
                setDrawSelectionByte(3, 0);
        }
    } else {
        if (OVL2_GS->stageEntryIndex == 0)
            setDrawSelectionByte(2, 2);
        else if (OVL2_CX->held & 4)
            setDrawSelectionByte(2, 1);
        else
            setDrawSelectionByte(2, 0);
        if (OVL2_GS->stageEntryIndex == GSW(0xE4) - 1)
            setDrawSelectionByte(3, 2);
        else if (OVL2_CX->held & 8)
            setDrawSelectionByte(3, 1);
        else
            setDrawSelectionByte(3, 0);
    }
    if (OVL2_GS->records[0][8].phase == 2)
        setDrawSelectionByte(4, 1);
    else
        setDrawSelectionByte(4, 0);
    if (OVL2_CX->missionSlot != 0x2A) {
        if (OVL2_CX->pressedOrRepeat & 8) {
            if (OVL2_CX->menuModeFlags & 0x10) {
                getStageEntryGroup(0, OVL2_GS->pageIds[OVL2_GS->stageEntryIndex]);
                if (OVL2_GS->stageEntryIndex < OVL2_GS->pageCount - 1)
                    OVL2_GS->stageEntryIndex++;
                else
                    OVL2_GS->stageEntryIndex = 0;
                GSW(0xC4) = 0;
                SND_F9EC8();
            } else if (OVL2_GS->stageEntryIndex < GSW(0xE4) - 1) {
                OVL2_GS->stageEntryIndex++;
                SND_F9EC8();
            }
        } else if (OVL2_CX->pressedOrRepeat & 4) {
            if (OVL2_CX->menuModeFlags & 0x10) {
                getStageEntryGroup(0, OVL2_GS->pageIds[OVL2_GS->stageEntryIndex]);
                if (OVL2_GS->stageEntryIndex > 0)
                    OVL2_GS->stageEntryIndex--;
                else
                    OVL2_GS->stageEntryIndex = OVL2_GS->pageCount - 1;
                GSW(0xC4) = 0;
                SND_F9EC8();
            } else if (OVL2_GS->stageEntryIndex > 0) {
                OVL2_GS->stageEntryIndex--;
                SND_F9EC8();
            }
        }
    }
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
    else
        stepStatPanelPreviewLoad(1);
    ok = 1;
    if (OVL2_CX->menuModeFlags & 0x10) {
        if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) {
            playGameSample(0x5B);
            playGameSample(0x3C);
            ((short *)menuPicker)[1] = 1;
            ((short *)menuPicker)[0] = 2;
        }
    } else {
        if (OVL2_GS->loadStep != 3)
            ok = 0;
        if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) {
            r = getMenuRampState(2);
            if (r == 2 && ok) {
                setMenuRamp(5, 3, -1, -1);
                setMenuRamp(6, 3, -1, -1);
                setMenuRamp(3, 3, -1, -1);
                setMenuRamp(8, 3, -1, -1);
                playGameSample(0x5B);
                playGameSample(0x3C);
                ((short *)menuPicker)[1] = 1;
                ((short *)menuPicker)[0] = 2;
            }
        }
    }
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) {
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(3, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
        setMenuRamp(6, 3, -1, -1);
        setMenuRamp(7, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
        playGameSample(0x5B);
        playGameSample(0x3B);
        retractMenuPathSprites();
        ((short *)menuPicker)[1] = 2;
        ((short *)menuPicker)[0] = 2;
    }
}

extern int getStageEntryId(int, unsigned int);
extern int defaultStageOption(int, unsigned, int);
extern int countStageOptions(int, unsigned int, int);

/* State step: when slot 6 is idle, f2 == 1 fills in the two pick lists and
 * f2 == 2 tears the screen down; otherwise fade the palette. */
void finishStatPanelBrowseTransition(void)
{
    setDrawSelectionByte(1, 0);
    if (OVL2_MN->transitionChoice == 1) {
        setDrawSelectionByte(4, 1);
    } else {
        setDrawSelectionByte(4, 0);
    }
    if (getMenuRampState(6) == 0) {
        if (OVL2_MN->transitionChoice == 1) {
            setMenuRamp(8, 1, 0, 0x19);
            resetDrawSlotOffset(0, 0xB);
            setActiveDrawSlotMask(0, 0x7A01);
            playGameSample(0x5A);
            OVL2_MN->panelStep = 3;
            OVL2_MN->chartFlags &= ~2;
            OVL2_CX->stageEntryId = getStageEntryId(OVL2_CX->missionSlot, OVL2_GS->stageEntryIndex);
            PICK->shownA = PICK->wantA = defaultStageOption(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0);
            PICK->shownB = PICK->wantB = defaultStageOption(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 1);
            PICK->countA = countStageOptions(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 0);
            PICK->countB = countStageOptions(OVL2_CX->missionSlot, OVL2_CX->stageEntryId, 1);
        }
        if (OVL2_MN->transitionChoice == 2) {
            requestStreamReset(0, 0);
            if (mapTracks[OVL2_CX->missionSlot].id != -1 && !(OVL2_CX->menuModeFlags & 0x10)) {
                initDrawSlotMotion(0, 5);
                initDrawSlotMotion(0, 6);
                setDrawSlotMotion(0, 7, 0, 0, 0x1F0, 0);
                setActiveDrawSlotMask(0, 0xE1);
                playGameSample(0x5A);
                OVL2_GS->viewerBank = 1;
            } else {
                OVL2_GS->menuBank = 0;
                OVL2_GS->menuPhase = 0;
                OVL2_GS->menuChoice = 0;
                initDrawSlotMotion(0, 1);
                if (OVL2_CX->menuModeFlags & 0x10) {
                    OVL2_CX->missionSlot = 0x3B;
                }
            }
            OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
            OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
            OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
            OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
            OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
            OVL2_GS->menuStep = 0;
            setMenuRamp(1, 1, 0, 0x28);
            OVL2_MN->chartFlags = 0;
            setResidentArenaCursor((int)menuPicker);
            stageScene->packetBuffers[1] = 0;
            stageScene->packetBuffers[0] = 0;
        }
    } else {
        emitScenePaletteFade(0x19 - getMenuRampValue(6));
    }
    if (OVL2_CX->menuModeFlags & 0x10) {
        drawStatPanelLines();
    }
}

void waitForLoadoutCards(void)
{
    setDrawSelectionByte(1, 1);
    setDrawSelectionByte(4, 0);
    if (getMenuRampState(8) == 2) {
        OVL2_MN->panelStep = 4;
        OVL2_MN->transitionChoice = 0;
    }
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
}

void handleLoadoutConfirmation(void)
{
    short *p;

    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
    if (OVL2_CX->pressed & 0x10) {
        if ((OVL2_CX->held & 0x2F) == 0) {
            setMenuRamp(8, 3, -1, -1);
            setMenuRamp(2, 3, -1, -1);
            setMenuRamp(8, 3, -1, -1);
            setMenuRamp(1, 3, -1, -1);
            setMenuRamp(7, 3, -1, -1);
            playGameSample(0x5B);
            playGameSample(0x3C);
            p = (short *)menuPicker;
            p[0] = 5;
            p[1] = 1;
        }
    }
    if (OVL2_CX->pressed & 0x20) {
        if ((OVL2_CX->held & 0x5F) == 0) {
            setMenuRamp(8, 3, -1, -1);
            playGameSample(0x5B);
            playGameSample(0x3B);
            p = (short *)menuPicker;
            p[0] = 5;
            p[1] = 2;
        }
    }
}

void finishLoadoutTransition(void)
{
    int n;

    if (OVL2_MN->transitionChoice == 2)
        setDrawSelectionByte(4, 0);
    else
        setDrawSelectionByte(4, 1);
    if (getMenuRampState(8) == 0) {
        if (OVL2_MN->transitionChoice == 1) {
            OVL2_MN->chartFlags = 0;
            OVL2_GS->viewerBank = 3;
            OVL2_GS->menuStep = 0;
            commitStatPanelLoadout();
            setResidentArenaCursor((int)menuPicker);
            updateMenuStream(3, 0);
            playGameSample(0x5A);
        }
        if (OVL2_MN->transitionChoice == 2) {
            if (!(OVL2_CX->menuModeFlags & 0x10)) {
                setMenuRamp(3, 1, 0, 0x19);
                setMenuRamp(5, 1, 0, 0x19);
                setMenuRamp(6, 1, 0, 0x19);
                n = 8;
            } else
                n = 3;
            setMenuRamp(n, 1, 0, 0x19);
            setActiveDrawSlotMask(0, 0x7701);
            playGameSample(0x5A);
            OVL2_MN->panelStep = 0;
            OVL2_MN->chartFlags |= 2;
        }
    } else
        emitScenePaletteFade(getMenuRampValue(8));
    if (OVL2_CX->menuModeFlags & 0x10)
        drawStatPanelLines();
}

extern int computeStatPanelUnlockMask(void);
/* Three bar values scaled by 38/15 and a byte copied to the selection. */
u8 cardPanelStats[16][4] = {
    {5, 13, 6, 0}, {8, 12, 4, 0},
    {14, 9, 6, 0}, {6, 13, 8, 1},
    {15, 0, 15, 1}, {10, 12, 10, 1},
    {0, 0, 0, 2}, {8, 8, 13, 0},
    {8, 13, 4, 0}, {12, 8, 2, 0},
    {2, 6, 6, 0}, {8, 8, 13, 1},
    {15, 6, 15, 1}, {15, 6, 0, 0},
    {15, 6, 0, 1}, {7, 8, 13, 0},
};

u32 statPanelRequest[3] = {0x83E, 0, 0};
Ovl2Stat initialPanelStats = {0};

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Ovl2Stat) == 0x18, "stat panel record");
#endif
void initStatPanel(void)
{
    int mask;
    int i;
    int n;

    mask = computeStatPanelUnlockMask();
    OVL2_GS->unlockMask = mask;
    requestStreamReset(0, 0);
    menuPicker = (long *)allocResidentBytes(0x13C);
    OVL2_MN->previewBuffer = (int)allocResidentBytes(0x4000);
    OVL2_MN->panelStep = 0;
    OVL2_MN->transitionChoice = 0;
    OVL2_MN->statsCopyPendingUse = 0;
    OVL2_GS->stageEntryIndex = 0;
    if (OVL2_CX->menuModeFlags & 0x10) {
        if (mask & 4)
            OVL2_CX->pageOpen[25] = 1;
        if (mask & 2)
            OVL2_CX->pageOpen[27] = 1;
        if (mask & 1) {
            OVL2_CX->pageOpen[31] = 1;
            OVL2_CX->pageOpen[32] = 1;
            OVL2_CX->pageOpen[33] = 1;
            OVL2_CX->pageOpen[34] = 1;
            OVL2_CX->pageOpen[35] = 1;
            OVL2_CX->pageOpen[36] = 1;
            OVL2_CX->pageOpen[1] = 1;
            OVL2_CX->pageOpen[2] = 1;
            OVL2_CX->pageOpen[18] = 1;
            OVL2_CX->pageOpen[19] = 1;
        }
        OVL2_GS->pageCount = 0;
        OVL2_GS->initialPage = 0;
        if (OVL2_CX->missionSlot == 0x2A) {
            OVL2_GS->pageIds[0] = 0x18;
            OVL2_GS->pageCount = 1;
        } else {
            for (i = 0; i < 0x40; i++) {
                if (OVL2_CX->pageOpen[i] == 1 && i != 0x18) {
                    OVL2_GS->pageIds[OVL2_GS->pageCount] = i;
                    if (OVL2_CX->stageEntryId == i)
                        OVL2_GS->initialPage = OVL2_GS->pageCount;
                    OVL2_GS->pageCount++;
                }
            }
        }
        OVL2_GS->stageEntryIndex = OVL2_GS->initialPage;
        if (OVL2_GS->pageIds[OVL2_GS->stageEntryIndex] != OVL2_CX->stageEntryId) {
            OVL2_GS->stageEntryIndex = 0;
            OVL2_GS->initialPage = 0;
        }
        OVL2_GS->stageEntryGroup = 0;
    }
    allocateOverlaySceneBuffers();
    initOverlaySceneCamera();
    OVL2_MN->previousStats = (int)&initialPanelStats;
    OVL2_MN->shownStats = OVL2_GS->statRecords + OVL2_GS->stageEntryIndex * 0x18;
    *((u8 *)menuPicker + 0x118) = 0;
    if (~OVL2_CX->menuModeFlags & 0x10)
        setMenuStreamRequestTable(statPanelRequest);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
    if (~OVL2_CX->menuModeFlags & 0x10)
        updateMenuStream(1, 0);
    playGameSample(0x5A);
    if (OVL2_CX->menuModeFlags & 0x10) {
        setMenuRamp(3, 1, 0, 0x19);
        n = 0xB;
    } else {
        setMenuRamp(2, 1, 0, 0x19);
        setMenuRamp(8, 1, 0, 0x19);
        setMenuRamp(1, 1, 0, 0x19);
        setMenuRamp(3, 1, 0, 0x19);
        setMenuRamp(0xB, 1, 0, 0x19);
        setMenuRamp(5, 1, 0, 0x19);
        n = 6;
    }
    setMenuRamp(n, 1, 0, 0x19);
    setMenuRamp(7, 1, 0, 0x19);
    setActiveDrawSlotMask(0, 0x7701);
    sceneObjectSlots[2]->flags |= 0x1C000;
    sceneObjectSlots[2]->modelIndex = 2;
    sceneObjectSlots[2]->position.vx = 0;
    sceneObjectSlots[2]->position.vy = 0;
    sceneObjectSlots[2]->position.vz = 0;
    sceneObjectSlots[2]->rotation.vx = 0;
    sceneObjectSlots[2]->rotation.vy = 0x1000;
    sceneObjectSlots[2]->rotation.vz = 0x1000;
    LoadImage(&OVL2_GS->paletteRect, (u_long *)OVL2_GS->paletteFrom);
    DrawSync(0);
    OVL2_MN->chartFlags = 3;
    initLoadoutCardSprites();
    stepStatPanelPreviewLoad(0);
    if (OVL2_CX->menuModeFlags & 0x10) {
        setMenuRamp(2, 3, -1, -1);
        setMenuRamp(8, 3, -1, -1);
    }
    OVL2_GS->menuStep += 1;
}

void runStatPanel(void)
{
    if (~OVL2_CX->menuModeFlags & 0x10) {
        if (*(short *)menuPicker != 5)
            updateMenuStream(1, 0);
    }
    if (*menuPicker != 0x20002) {
        ClearOTagR((unsigned long *)stageScene->activeOrderingTable, 0x40);
        setaddr(stageScene->activeOrderingTable, getaddr(OVL2_GS->activeOrderingTable + 3)), setaddr(OVL2_GS->activeOrderingTable + 3, stageScene->activeOrderingTable + 0xFC);
        drawStatPanelPreview();
    }
    if ((unsigned)(*(unsigned short *)menuPicker - 3) < 3) {
        updateLoadoutCardSelection();
        OVL2_GS->packetCursor = drawPickCards(OVL2_GS->packetCursor, (int)OVL2_GS->activeOrderingTable);
    }
    OVL2_GS->packetCursor = drawStatChart(OVL2_GS->packetCursor);
    statPanelSteps[*(short *)menuPicker]();
    updateMenuStream(0, 0);
}

/* Only stage zero also writes the selected group. */
int selectMenuStageGroup(int stage)
{
    int result;

    if (stage == 0) {
        OVL2_GS->stageGroup = 1;
        goto returnOne; /* FAKE(goto): share the return with stages 20 to 34 and 54 so the store uses the result register */
    }
    if (stage < 0x14)
        return 0;
    if (stage < 0x23)
        goto returnOne;
    if (stage < 0x28)
        return 3;
    if (stage < 0x2D)
        return 2;
    if (stage < 0x31)
        return 3;
    if (stage < 0x36)
        return 2;
    if (stage == 0x36) {
returnOne:
        return 1;
    }
    if (stage < 0x39)
        return 2;
    result = stage < 0x3B;
    if (result)
        result = 3;
    return result;
}
