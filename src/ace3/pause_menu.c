#include "ace3/scene_flow.h"

FadeState *stageFadePtr;
DisplayScene *displayScene;
DisplayControl *displayControl;

#ifndef REGION_INTERNATIONAL
u_long *emitPauseSprite(s32 x, s32 y, u32 ot, u_long *prim, PauseSprite *uv, s32 shade)
{
    ((s16 *)prim)[4] = x;
    ((s16 *)prim)[5] = y;
    prim[1] = shade | (shade << 8) | (shade << 16) | 0x66000000;
    prim[3] = uv->packet.uv;
    prim[4] = uv->packet.wh;
    prim[0] = *(u32 *)ot | 0x04000000;
    *(u32 *)ot = ((u32)prim << 8) >> 8;
    return prim + 5;
}

/* Links a three-word packet in front of an ordering table entry. */
#endif

#define ADD_LEN3(ot, p) (*(u_long *)(p) = *(u_long *)(ot) | 0x03000000, *(u_long *)(ot) = (u_long)(p) << 8 >> 8)

u_long *emitPausePanel(u32 ot, u_long *prim, RECT *rect, s32 mode)
{
    s32 x = rect->x;
    s32 y = rect->y;
    s32 w = rect->w;
    s32 h = rect->h;
    s32 clut;
    u32 corner;
    u32 edge;
    u32 fill;
    SPRT_8 *sp;
    TILE *tl;

    switch (mode) {
    case 1:
        clut = PAUSE_CLUT + 0x80;
        corner = 0x76808080;
        edge = 0x62000000;
        fill = 0x62484848;
        break;
    case 2:
        clut = PAUSE_CLUT;
        corner = 0x76808080;
        edge = 0x62000098;
        fill = 0x620030F8;
        break;
    default:
        clut = PAUSE_CLUT;
        corner = 0x74808080;
        edge = 0x60000098;
        fill = 0x600030F8;
        break;
    }
    /* Four 8x8 corner sprites, then four edge tiles and three fill tiles.
     * Colour and code go in as one word, as do the texture corner and CLUT. */
    sp = (SPRT_8 *)prim;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x;
    sp->y0 = y;
    *(u_long *)&sp->u0 = (clut << 16) | 0x40E8;
    ADD_LEN3(ot, sp);
    sp++;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x + w - 8;
    sp->y0 = y;
    *(u_long *)&sp->u0 = (clut << 16) | 0x40F8;
    ADD_LEN3(ot, sp);
    sp++;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x;
    sp->y0 = y + h - 8;
    *(u_long *)&sp->u0 = (clut << 16) | 0x50E8;
    ADD_LEN3(ot, sp);
    sp++;
    *(u_long *)&sp->r0 = corner;
    sp->x0 = x + w - 8;
    sp->y0 = y + h - 8;
    *(u_long *)&sp->u0 = (clut << 16) | 0x50F8;
    ADD_LEN3(ot, sp);
    sp++;
    tl = (TILE *)sp;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x;
    tl->y0 = y + 8;
    tl->w = 2;
    tl->h = h - 16;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x + w - 2;
    tl->y0 = y + 8;
    tl->w = 2;
    tl->h = h - 16;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x + 8;
    tl->y0 = y;
    tl->w = w - 16;
    tl->h = 2;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = edge;
    tl->x0 = x + 8;
    tl->y0 = y + h - 2;
    tl->w = w - 16;
    tl->h = 2;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = fill;
    tl->x0 = x + 8;
    tl->y0 = y + 2;
    tl->w = w - 16;
    tl->h = 6;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = fill;
    tl->x0 = x + 2;
    tl->y0 = y + 8;
    tl->w = w - 4;
    tl->h = h - 16;
    ADD_LEN3(ot, tl);
    tl++;
    *(u_long *)&tl->r0 = fill;
    tl->x0 = x + 8;
    tl->y0 = y + h - 8;
    tl->w = w - 16;
    tl->h = 6;
    ADD_LEN3(ot, tl);
    tl++;
    return (u_long *)tl;
}

u32 *emitPauseDrawMode(u32 *a0, u32 *a1, int a2)
{
    ((u8 *)a1)[3] = 1;
    a1[1] = (a2 & 0x9FF) | 0xE1000000;
    a1[0] = (a1[0] & 0xFF000000) | (a0[0] & 0xFFFFFF);
    a0[0] = (a0[0] & 0xFF000000) | ((u32)a1 & 0xFFFFFF);
    return a1 + 2;
}

#define P ((PadX *)gameDisplayState)

void updatePauseMenuInput(void) {
    StageScene *a = stageScene;
    PadX *p;
    short *s;
    a->flags |= 0x40;
    s = (short *)((char *)a + 0x29C);
    if (P->pressedOrRepeat & 1) {
        *(u16 *)((char *)a + 0x29C) -= 1;
    }
    if (P->pressedOrRepeat & 2) {
        *(u16 *)((char *)a + 0x29C) += 1;
    }
    if (*(short *)((char *)a + 0x29C) < 0) {
        *(short *)((char *)a + 0x29C) = 4;
    }
    if (!(*(short *)((char *)a + 0x29C) < 5)) {
        *(short *)((char *)a + 0x29C) = 0;
    }
    if (*(short *)((char *)a + 0x29C) == 1) {
        PadX *q = P;
        if (q->pressedOrRepeat & 0xC) {
            q->targetTrackingCameraEnabled = q->targetTrackingCameraEnabled == 0;
        }
    }
    if (*s == 2) {
        PadX *r = P;
        if (r->pressedOrRepeat & 0xC) {
            r->hudHidden = r->hudHidden == 0;
            if (P->hudHidden) {
                setStageHudVisible(0);
            } else {
                setStageHudVisible(1);
            }
        }
    }
    if (P->pressed & 0x40) {
        *s = 0;
    }
    p = P;
    if (p->pressed & 0x10) {
        switch (*s) {
        case 0:
            p->flags |= 0x8000000;
            break;
        case 3:
            p->flags |= 0x8000000;
            stageScene->flags |= 0x40000000;
            break;
        case 4:
            p->flags |= 0x8000000;
            stageScene->flags |= 0x80000000;
            break;
        }
    }
}

extern PauseSprite pauseSprites[];
extern s32 pauseRows[];
/* Keep the frame and highlight references absolute. */
extern RECT pauseFrame[];
extern RECT pauseHighlight[];
u_long *emitPausePanel(u32 ot, u_long *prim, RECT *rect, s32 mode);

#ifndef REGION_INTERNATIONAL
u_long *drawPauseMenu(u32 a0, u_long *a1)
{
    RECT frame = pauseFrame[0];
    RECT box = pauseHighlight[0];
    s16 *sel = &CAM->menuRows.pauseRow;

    if (*sel == 0) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[0], a0, a1, &pauseSprites[1], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[0], a0, a1, &pauseSprites[1], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 1) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[8], 0x60);
        a1 = emitPauseSprite(box.x + 0x33, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[7], 0x60);
        a1 = emitPauseSprite(box.x + 0x71, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[3 + gameDisplayState->targetTrackingEnabled], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[8], 0x40);
        a1 = emitPauseSprite(box.x + 0x33, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[7], 0x40);
        a1 = emitPauseSprite(box.x + 0x71, box.y + 5 + pauseRows[1], a0, a1, &pauseSprites[3 + gameDisplayState->targetTrackingEnabled], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 2) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[2], a0, a1, &pauseSprites[2], 0x60);
        a1 = emitPauseSprite(box.x + 0x72, box.y + 5 + pauseRows[2], a0, a1, gameDisplayState->hideHud == 0 ? &pauseSprites[4] : &pauseSprites[3], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[2], a0, a1, &pauseSprites[2], 0x40);
        a1 = emitPauseSprite(box.x + 0x72, box.y + 5 + pauseRows[2], a0, a1, gameDisplayState->hideHud == 0 ? &pauseSprites[4] : &pauseSprites[3], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 3) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[9], 0x60);
        a1 = emitPauseSprite(box.x + 0x19, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[10], 0x60);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[6], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[9], 0x40);
        a1 = emitPauseSprite(box.x + 0x19, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[10], 0x40);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[3], a0, a1, &pauseSprites[6], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 4) {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[5], 0x60);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[6], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 6, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[5], 0x40);
        a1 = emitPauseSprite(box.x + 0x50, box.y + 5 + pauseRows[4], a0, a1, &pauseSprites[6], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    box.y += pauseRows[*sel];
    a1 = emitPausePanel(a0, a1, &box, 1);
    a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    a1 = emitPausePanel(a0, a1, &frame, 2);
    a1 = emitPauseSprite(0x7D, 0x4A, a0, a1, &pauseSprites[0], 0xC0);
    return (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x15);
}
#else
extern const u8 **promptTranslations[];
int measureLocalizedPrompt(const u8 *);
u_long *drawLocalizedPrompt(u_long *, u_long *, int, int, int, int, int);

u_long *drawPauseMenu(u32 ot, u_long *p)
{
    RECT frame = pauseFrame[0];
    RECT box = pauseHighlight[0];
    s16 *sel = &stageScene->menuRows.pauseRow;
    int color;
    int id;

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[0], 0x808080, 0, 5);
    if (*sel == 0)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[1], 0x808080, 0, 6);
    id = gameDisplayState->targetTrackingEnabled ? 7 : 8;
    p = drawLocalizedPrompt((u_long *)ot, p, box.x + box.w - 6, box.y + 2 + pauseRows[1], 0x808080, 2, id);
    if (*sel == 1)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[2], 0x808080, 0, 12);
    id = gameDisplayState->hideHud ? 8 : 7;
    p = drawLocalizedPrompt((u_long *)ot, p, box.x + box.w - 6, box.y + 2 + pauseRows[2], 0x808080, 2, id);
    if (*sel == 2)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[3], 0x808080, 0, 9);
    if (*sel == 3)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);

    p = drawLocalizedPrompt((u_long *)ot, p, box.x + 8, box.y + 2 + pauseRows[4], 0x808080, 0, 10);
    if (*sel == 4)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    box.y += pauseRows[*sel];
    p = emitPausePanel(ot, p, &box, 1);
    p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    p = emitPausePanel(ot, p, &frame, 2);
    color = (gameDisplayState->presentationCount << 3) & 511;
    if (color >= 256)
        color = 511 - color;
    color |= color << 8 | color << 16;
    p = drawLocalizedPrompt((u_long *)ot, p, 160, 72, color, 1, 1);
    color &= 0xFF0000;
    p = drawLocalizedPrompt((u_long *)ot, p, 161, 73, color, 1, 1);
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x15);
}
#endif

void updateMissionConfirmInput(void *unusedFirst, void *unusedSecond)
{
    StageMenuRows *p;

    stageScene->flags |= 0x40;
    p = &stageScene->menuRows;
    if (gameDisplayState->input.pressedOrRepeat & 1) {
        p->confirmRow--;
    }
    if (gameDisplayState->input.pressedOrRepeat & 2) {
        p->confirmRow++;
    }
    if (p->confirmRow < 0) {
        p->confirmRow = 1;
    }
    if (p->confirmRow >= 2) {
        p->confirmRow = 0;
    }
    if (gameDisplayState->input.pressed & 0x10) {
        switch (p->confirmRow) {
        case 0:
            stageScene->flags |= 0x40000000;
            break;
        case 1:
            stageScene->flags |= 0x80000000;
            break;
        }
    }
}

void updateRetryPromptInput(void)
{
    StageScene *p;
    int v;

    p = stageScene;
    v = p->flags;
    p->flags = v | 0x40;
    if (gameDisplayState->input.pressed & 0x40) {
        p->flags = v | 0x60;
    }
}

/* The frame and the highlight bar of the two-choice prompt: this function's two local
 * initialisers, declared without a size like the pair above. */
extern RECT confirmFrame[];
extern RECT confirmHighlight[];
/* The two rows' vertical offsets; retail indexes them from their own address. */
extern s32 confirmRows[];

#ifndef REGION_INTERNATIONAL
u_long *drawMissionConfirmPrompt(int a0, u_long *a1)
{
    RECT frame = confirmFrame[0];
    RECT box = confirmHighlight[0];
    StageMenuRows *sel = &CAM->menuRows;

    if (sel->confirmRow == 0) {
        a1 = emitPauseSprite(box.x + 0x3A, box.y + 5 + confirmRows[0], a0, a1, &pauseSprites[12], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 0x3A, box.y + 5 + confirmRows[0], a0, a1, &pauseSprites[12], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (sel->confirmRow == 1) {
        a1 = emitPauseSprite(box.x + 0x40, box.y + 5 + confirmRows[1], a0, a1, &pauseSprites[13], 0x60);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = emitPauseSprite(box.x + 0x40, box.y + 5 + confirmRows[1], a0, a1, &pauseSprites[13], 0x40);
        a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    }
    box.y += confirmRows[sel->confirmRow];
    a1 = emitPausePanel(a0, a1, &box, 1);
    a1 = (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x55);
    a1 = emitPausePanel(a0, a1, &frame, 2);
    a1 = emitPauseSprite(0x7D, 0x5A, a0, a1, &pauseSprites[14], 0xC0);
    return (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x15);
}
#else
u_long *drawMissionConfirmPrompt(int ot, u_long *p)
{
    RECT frame = confirmFrame[0];
    RECT box = confirmHighlight[0];
    StageMenuRows *sel = &stageScene->menuRows;
    int color;

    p = drawLocalizedPrompt((u_long *)ot, p, 160, box.y + 2 + confirmRows[0], 0x808080, 1, 3);
    if (sel->confirmRow == 0)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    p = drawLocalizedPrompt((u_long *)ot, p, 160, box.y + 2 + confirmRows[1], 0x808080, 1, 4);
    if (sel->confirmRow == 1)
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    else
        p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    box.y += confirmRows[sel->confirmRow];
    p = emitPausePanel(ot, p, &box, 1);
    p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x55);
    p = emitPausePanel(ot, p, &frame, 2);
    color = (gameDisplayState->presentationCount << 3) & 511;
    if (color >= 256)
        color = 511 - color;
    color |= color << 8 | color << 16;
    p = drawLocalizedPrompt((u_long *)ot, p, 160, 90, color, 1, 0);
    color &= 0xFF0000;
    p = drawLocalizedPrompt((u_long *)ot, p, 161, 91, color, 1, 0);
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x15);
}
#endif

extern char stageRetryPrompt[];
extern char stageExitPrompt[];
extern char stageTitleText[];

#ifdef REGION_INTERNATIONAL
INCLUDE_RODATA(RESIDENT_ASM "/pause_menu", stageLabelData);
INCLUDE_RODATA(RESIDENT_ASM "/pause_menu", stageTitleText);
#else
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/pause_menu", stageRetryPrompt);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/pause_menu", stageExitPrompt);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/pause_menu", stageTitleText);
#endif

#ifdef REGION_INTERNATIONAL
u_long *drawLocalizedPrompt(u_long *, u_long *, int, int, int, int, int);
#endif

u_long *drawRetryPrompt(u_long *a0, u_long *a1)
{
    int x;
    int y;

    x = (u16)angleSinTable[((u32)stageScene->sceneTicks << 8) & 0x3F00];
    x = (short)x >> 2;
    if (x < 0) x = -x;
    y = (x >> 6) << 8;
#ifdef REGION_INTERNATIONAL
    a1 = drawLocalizedPrompt(a0, a1, 160, 212, y, 1, 11);
    return (u_long *)emitPauseDrawMode((u32 *)a0, (u32 *)a1, 0x35);
#else
    return drawPromptText(a0, a1, 0x28, 0xD4, y, stageRetryPrompt);
#endif
}

extern PauseSprite exitSprites[];

u_long *drawExitPrompt(u_long *ot, u_long *prim)
{
    s32 fade;
#ifdef REGION_INTERNATIONAL
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
    prim = drawLocalizedPrompt(ot, prim, 16, 28, 0x808080, 0, 2);
    prim = drawLocalizedPrompt(ot, prim, 17, 29, 0x800000, 0, 2);
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x15);
#else
    s16 shade;

    shade = angleSinTable[((u32)gameDisplayState->frameCounter << 9) & 0x3E00];
    shade = (((shade >> 3) + 0x800) * 9) >> 8;
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
    prim = emitPauseSprite(0x10, 0x1C, (u32)ot, prim, &exitSprites[0], shade);
    prim = emitPauseSprite(0x2D, 0x1C, (u32)ot, prim, &exitSprites[1], shade);
    prim = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
#endif
    fade = stageScene->sceneTicks;
    if (fade >= 91) {
        fade = (fade - 90) << 2;
        if (fade >= 65) {
            fade = 64;
        }
#ifdef REGION_INTERNATIONAL
        prim = drawLocalizedPrompt(ot, prim, 160, RENDER_HEIGHT - 28, fade << 8, 1, 11);
    }
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)prim, 0x35);
#else
        prim = drawPromptText(ot, prim, 0x30, 0xD4, fade << 8, stageExitPrompt);
    }
    return prim;
#endif
}

#ifdef REGION_INTERNATIONAL
u_long *drawLocalizedLabelPair(u_long *ot, u_long *p, int x, int y, int difficulty)
{
    int color = 0x8000;
    u8 labels[] = {14, 15, 16, 16};
    const u8 *title = promptTranslations[13][gameDisplayState->languageId];

    p = (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x35);
    p = drawLocalizedPrompt(ot, p, x, y, color, 0, 13);
    x += measureLocalizedPrompt(title);
    p = drawLocalizedPrompt(ot, p, x, y, color, 0, labels[difficulty]);
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x15);
}
#endif

u_long *drawTitleRule(u_long *ot, u_long *prim, int fade)
{
    int scaled, color;

    if (fade >= 0x1001)
        fade = 0x1000;
    if (fade < 0)
        fade = 0;

    scaled = fade * 124;
    color = (scaled / 4096) >> 1;

    color <<= 8;
    prim[1] = 0x62000000 | color;
    ((short *)prim)[5] = RENDER_HEIGHT - 24;
    ((short *)prim)[6] = 0x140;
    ((short *)prim)[4] = 0;
    ((short *)prim)[7] = 2;

    *prim = *ot | 0x3000000;
    *ot = ((u32)prim << 8) >> 8;
    prim += 4;

    color = fade / 64;
    color >>= 1;
    color <<= 8;
    return drawPromptText(ot, prim, 0xE0, RENDER_HEIGHT - 32, color, stageTitleText);
}

u_long *drawPromptText(u_long *ot, u_long *p, int x, int y, int color, char *text)
{
    int c;
    u_long *q;

    c = (u8)*text++;
    while (c != 0) {
        c -= 0x20;
        if (c != 0) {
            q = p;
            q[1] = color | 0x76000000;
            q[3] = ((c & 0xF) * 8 + 0x80) | ((c >> 4) * 0x800 + 0x4700) | 0x7F980000;
            ((short *)q)[4] = x;
            ((short *)q)[5] = y;
            *p = *ot | 0x3000000;
            *ot = ((unsigned)p << 8) >> 8;
            p += 4;
            if (c == 0x2D)
                x++;
            else if (c == 0x37)
                x++;
            if (c == 0x3B || c == 0x3D)
                x -= 4;
            if ((unsigned)(c - 0x1A) < 2)
                x -= 5;
        }
        x += 8;
        c = (u8)*text++;
    }
    return (u_long *)emitPauseDrawMode((u32 *)ot, (u32 *)p, 0x36);
}

void setStageHudVisible(s32 visible)
{
    if (visible == 0 ||
        ((PadX *)gameDisplayState)->hudHidden != 0 ||
        (stageScene->activeCamera->mode & 0x800)) {
        stageScene->flags |= 1;
    } else {
        stageScene->flags &= -2;
    }
}

#ifdef REGION_INTERNATIONAL
typedef struct {
    s16 clut;
    u16 uv;
    u8 width, height;
    s16 yOffset;
} PromptGlyph;

extern PromptGlyph promptGlyphs[];

u_long *drawLocalizedGlyphs(u_long *ot, u_long *p, int x, int y, int color, const u8 *text)
{
    SPRT *sprite = (SPRT *)p;
    int c = *text++;

    while (c != 0) {
        c -= ' ';
        if (c != 0) {
            PromptGlyph *glyph = &promptGlyphs[c];
            int width, height;
            u32 uv;

            *(u_long *)&sprite->r0 = color | 0x66000000;
            uv = ((u32)glyph->clut << 16) | glyph->uv;
            width = glyph->width;
            height = glyph->height;
            sprite->x0 = x;
            *(u_long *)&sprite->u0 = uv;
            sprite->y0 = y + glyph->yOffset;
            x += width;
            sprite->w = width;
            sprite->h = height;
            sprite->tag = *ot | 0x04000000;
            *ot = (u_long)sprite << 8 >> 8;
            sprite++;
        } else {
            x += 6;
        }
        c = *text++;
    }

    /* Returning through p keeps the tag base in t3 and the sprite height cursor in t0 on PSX GCC. */
    p = (u_long *)sprite;
    return p;
}

int measureLocalizedPrompt(const u8 *text)
{
    int w = 0;
    int c;
    while ((c = *text++) != 0) {
        c -= ' ';
        if (c != 0)
            w += promptGlyphs[c].width;
        else
            w += 6;
    }
    return w;
}

u_long *drawLocalizedPrompt(u_long *ot, u_long *p, int x, int y, int color, int align, int id)
{
    const u8 *text = promptTranslations[id][gameDisplayState->languageId];

    switch (align) {
    case 1:
        x -= measureLocalizedPrompt(text) >> 1;
        break;
    case 2:
        x -= measureLocalizedPrompt(text);
        break;
    }
    p = drawLocalizedGlyphs(ot, p, x, y, color, text);
    return p;
}
#endif

void clearStageReadPending(s32 result)
{
    stageFadePtr->readPending = 0;
}

extern short firstStageFiles[];
extern void initStageLoadDisplay(void);
extern u_long *queueFadeTile(u_long *, u_long *, int);

int stepStageLoading(void)
{
    int r;
    GameDisplayState *p;
    FadeState *t;
    int z;

    r = getActiveStreamId();
    p = gameDisplayState;
    if (r == firstStageFiles[p->missionSlot]) {
        stageFadePtr->readPhase = 1;
        stageFadePtr->readProgress = getStreamReadProgress(0);
    } else if (r == secondStageFiles[p->stageEntryId]) {
        stageFadePtr->readPhase = 2;
        stageFadePtr->readProgress = getStreamReadProgress(0);
    }
    if (stageFadePtr->loadTicks <= 0) {
        initStageLoadDisplay();
    }
    if ((unsigned short)(stageFadePtr->loadTicks - 1) < 2) {
        gameDisplayState->framePacketCursor =
            queueFadeTile(gameDisplayState->frameOrderingTable,
                          gameDisplayState->framePacketCursor, 0);
    }
    if (stageFadePtr->loadTicks >= 3) {
        drawStageLoadDisplay();
    }
    t = stageFadePtr;
    z = t->readPending == 0;
    t->loadTicks = t->loadTicks + 1;
    return z << 26;
}

extern u8 stageFadeModes[60];
void disableGameVoiceReverb(void);
void advanceStageEntry(void);

int loadFirstStageFile(void)
{
    int stage;
    void *t;

    requestStreamReset(0, 0);
    disableGameVoiceReverb();
    if (gameDisplayState->replayCycleMode)
        advanceStageEntry();
    gameDisplayState->transitionFlag = 0;
    stage = gameDisplayState->missionSlot;
    gameDisplayState->stageCrashCount = 0;
    gameDisplayState->f3AC = 0;
    displayScene->streamReadSlot = firstStageFiles[stage];
    t = allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    stageFadePtr->readPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, (int)t, clearStageReadPending);
    displayControl->displayMode = 0;
    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 1;
    stageFadePtr->loadTicks = 0;
    stageFadePtr->loadDisplayMode = stageFadeModes[stage];
    if (gameDisplayState->replayCycleMode)
        stageFadePtr->loadDisplayMode = 1;
    stageFadePtr->readPhase = 0;
    stageFadePtr->readProgress = 0;
    stepStageLoading();
    return 0x4000000;
}

#ifdef REGION_INTERNATIONAL
/* drawLocalizedGlyphs indexes bytes from space through 0xFF. Each palette has
 * three rows of 18 cells, with a 14-pixel horizontal pitch. */
#define PROMPT_GLYPH(palette, col, row, width, dy) \
    {0x5016 + (palette) * 64, ((96 + (row) * 10) << 8) | ((col) * 14), width, 10, dy}
PromptGlyph promptGlyphs[224] = {
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  1, 0,  5, 0),
    PROMPT_GLYPH(0,  2, 0,  6, 0),
    PROMPT_GLYPH(0,  3, 0,  8, 0),
    PROMPT_GLYPH(0,  4, 0, 10, 0),
    PROMPT_GLYPH(0,  5, 0,  8, 0),
    PROMPT_GLYPH(0,  6, 0, 11, 0),
    PROMPT_GLYPH(0,  7, 0,  3, 0),
    PROMPT_GLYPH(0,  8, 0,  6, 1),
    PROMPT_GLYPH(0,  9, 0,  6, 1),
    PROMPT_GLYPH(0, 10, 0,  6, 0),
    PROMPT_GLYPH(0, 11, 0,  7, 0),
    PROMPT_GLYPH(0, 12, 0,  4, 1),
    PROMPT_GLYPH(0, 13, 0,  7, 0),
    PROMPT_GLYPH(0, 14, 0,  4, 0),
    PROMPT_GLYPH(0, 15, 0, 11, 0),
    PROMPT_GLYPH(0, 16, 0, 11, 0),
    PROMPT_GLYPH(0, 17, 0, 11, 0),
    PROMPT_GLYPH(0,  0, 1, 11, 0),
    PROMPT_GLYPH(0,  1, 1, 11, 0),
    PROMPT_GLYPH(0,  2, 1, 11, 0),
    PROMPT_GLYPH(0,  3, 1, 11, 0),
    PROMPT_GLYPH(0,  4, 1, 11, 0),
    PROMPT_GLYPH(0,  5, 1, 11, 0),
    PROMPT_GLYPH(0,  6, 1, 11, 0),
    PROMPT_GLYPH(0,  7, 1, 11, 0),
    PROMPT_GLYPH(0,  8, 1,  4, 0),
    PROMPT_GLYPH(0,  9, 1,  4, 0),
    PROMPT_GLYPH(0, 10, 1,  6, 0),
    PROMPT_GLYPH(0, 11, 1,  6, 0),
    PROMPT_GLYPH(0, 12, 1,  6, 0),
    PROMPT_GLYPH(0, 13, 1, 11, 0),
    PROMPT_GLYPH(0, 14, 1,  8, 0),
    PROMPT_GLYPH(0, 15, 1, 11, 0),
    PROMPT_GLYPH(0, 16, 1, 11, 0),
    PROMPT_GLYPH(0, 17, 1, 11, 0),
    PROMPT_GLYPH(0,  0, 2, 11, 0),
    PROMPT_GLYPH(0,  1, 2, 11, 0),
    PROMPT_GLYPH(0,  2, 2, 11, 0),
    PROMPT_GLYPH(0,  3, 2, 11, 0),
    PROMPT_GLYPH(0,  4, 2, 12, 0),
    PROMPT_GLYPH(0,  5, 2,  8, 0),
    PROMPT_GLYPH(0,  6, 2, 10, 0),
    PROMPT_GLYPH(0,  7, 2, 10, 0),
    PROMPT_GLYPH(0,  8, 2, 10, 0),
    PROMPT_GLYPH(0,  9, 2, 12, 0),
    PROMPT_GLYPH(0, 10, 2, 11, 0),
    PROMPT_GLYPH(0, 11, 2, 11, 0),
    PROMPT_GLYPH(0, 12, 2, 11, 0),
    PROMPT_GLYPH(0, 13, 2, 12, 0),
    PROMPT_GLYPH(0, 14, 2, 11, 0),
    PROMPT_GLYPH(0, 15, 2, 11, 0),
    PROMPT_GLYPH(0, 16, 2, 10, 0),
    PROMPT_GLYPH(0, 17, 2, 11, 0),
    PROMPT_GLYPH(1,  0, 0, 13, 0),
    PROMPT_GLYPH(1,  1, 0, 12, 0),
    PROMPT_GLYPH(1,  2, 0, 14, 0),
    PROMPT_GLYPH(1,  3, 0, 11, 0),
    PROMPT_GLYPH(1,  4, 0, 12, 0),
    PROMPT_GLYPH(1,  5, 0,  6, 0),
    PROMPT_GLYPH(1,  6, 0, 11, 0),
    PROMPT_GLYPH(1,  7, 0,  6, 0),
    PROMPT_GLYPH(1,  8, 0,  4, 0),
    PROMPT_GLYPH(1,  9, 0, 11, 1),
    PROMPT_GLYPH(1, 10, 0,  4, 0),
    PROMPT_GLYPH(1, 11, 0, 10, 0),
    PROMPT_GLYPH(1, 12, 0, 10, 0),
    PROMPT_GLYPH(1, 13, 0, 10, 0),
    PROMPT_GLYPH(1, 14, 0, 10, 0),
    PROMPT_GLYPH(1, 15, 0, 10, 0),
    PROMPT_GLYPH(1, 16, 0,  8, 0),
    PROMPT_GLYPH(1, 17, 0, 10, 2),
    PROMPT_GLYPH(1,  0, 1, 10, 0),
    PROMPT_GLYPH(1,  1, 1,  4, 0),
    PROMPT_GLYPH(1,  2, 1,  6, 0),
    PROMPT_GLYPH(1,  3, 1,  9, 0),
    PROMPT_GLYPH(1,  4, 1,  4, 0),
    PROMPT_GLYPH(1,  5, 1, 11, 0),
    PROMPT_GLYPH(1,  6, 1, 10, 0),
    PROMPT_GLYPH(1,  7, 1, 10, 0),
    PROMPT_GLYPH(1,  8, 1, 10, 2),
    PROMPT_GLYPH(1,  9, 1, 10, 2),
    PROMPT_GLYPH(1, 10, 1,  7, 0),
    PROMPT_GLYPH(1, 11, 1, 10, 0),
    PROMPT_GLYPH(1, 12, 1,  8, 0),
    PROMPT_GLYPH(1, 13, 1, 10, 0),
    PROMPT_GLYPH(1, 14, 1, 11, 0),
    PROMPT_GLYPH(1, 15, 1, 11, 0),
    PROMPT_GLYPH(1, 16, 1, 10, 0),
    PROMPT_GLYPH(1, 17, 1, 10, 2),
    PROMPT_GLYPH(1,  0, 2, 10, 0),
    PROMPT_GLYPH(1,  1, 2,  6, 0),
    PROMPT_GLYPH(1,  2, 2,  3, 0),
    PROMPT_GLYPH(1,  3, 2,  6, 0),
    PROMPT_GLYPH(1,  4, 2,  6, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(2, 15, 2, 10, 2),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3, 12, 0, 12, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(2, 16, 2, 11, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3,  5, 0,  3, 0),
    PROMPT_GLYPH(3,  6, 0,  3, 0),
    PROMPT_GLYPH(3,  7, 0,  6, 0),
    PROMPT_GLYPH(3,  8, 0,  6, 0),
    PROMPT_GLYPH(3, 11, 0,  7, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(2, 17, 2, 11, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3,  1, 0, 13, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3,  2, 0, 11, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3,  3, 0,  5, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3,  9, 0,  8, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3, 10, 0,  8, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(0,  0, 0, 14, 0),
    PROMPT_GLYPH(3,  4, 0, 11, 0),
    PROMPT_GLYPH(1,  5, 2, 11, 0),
    PROMPT_GLYPH(1,  6, 2, 11, 0),
    PROMPT_GLYPH(1,  7, 2, 11, 0),
    PROMPT_GLYPH(1,  8, 2, 11, 0),
    PROMPT_GLYPH(1,  9, 2, 11, 0),
    PROMPT_GLYPH(1, 10, 2, 11, 0),
    PROMPT_GLYPH(1, 11, 2, 14, 0),
    PROMPT_GLYPH(1, 12, 2, 11, 2),
    PROMPT_GLYPH(1, 13, 2, 11, 0),
    PROMPT_GLYPH(1, 14, 2, 11, 0),
    PROMPT_GLYPH(1, 15, 2, 11, 0),
    PROMPT_GLYPH(1, 16, 2, 11, 0),
    PROMPT_GLYPH(1, 17, 2,  8, 0),
    PROMPT_GLYPH(2,  0, 0,  8, 0),
    PROMPT_GLYPH(2,  1, 0,  8, 0),
    PROMPT_GLYPH(2,  2, 0,  8, 0),
    PROMPT_GLYPH(2,  3, 0, 12, 0),
    PROMPT_GLYPH(2,  4, 0, 11, 0),
    PROMPT_GLYPH(2,  5, 0, 11, 0),
    PROMPT_GLYPH(2,  6, 0, 11, 0),
    PROMPT_GLYPH(2,  7, 0, 11, 0),
    PROMPT_GLYPH(2,  8, 0, 11, 0),
    PROMPT_GLYPH(2,  9, 0, 11, 0),
    PROMPT_GLYPH(2, 10, 0,  7, 0),
    PROMPT_GLYPH(2, 11, 0, 11, 0),
    PROMPT_GLYPH(2, 12, 0, 11, 0),
    PROMPT_GLYPH(2, 13, 0, 11, 0),
    PROMPT_GLYPH(2, 14, 0, 11, 0),
    PROMPT_GLYPH(2, 15, 0, 11, 0),
    PROMPT_GLYPH(2, 16, 0, 11, 0),
    PROMPT_GLYPH(2, 17, 0, 11, 0),
    PROMPT_GLYPH(2,  0, 1, 12, 0),
    PROMPT_GLYPH(2,  1, 1, 10, 0),
    PROMPT_GLYPH(2,  2, 1, 10, 0),
    PROMPT_GLYPH(2,  3, 1, 10, 0),
    PROMPT_GLYPH(2,  4, 1, 10, 0),
    PROMPT_GLYPH(2,  5, 1, 10, 0),
    PROMPT_GLYPH(2,  6, 1, 10, 0),
    PROMPT_GLYPH(2,  7, 1, 10, 0),
    PROMPT_GLYPH(2,  8, 1, 10, 2),
    PROMPT_GLYPH(2,  9, 1, 10, 0),
    PROMPT_GLYPH(2, 10, 1, 10, 0),
    PROMPT_GLYPH(2, 11, 1, 10, 0),
    PROMPT_GLYPH(2, 12, 1, 10, 0),
    PROMPT_GLYPH(2, 13, 1, 14, 0),
    PROMPT_GLYPH(2, 14, 1,  4, 0),
    PROMPT_GLYPH(2, 15, 1,  4, 0),
    PROMPT_GLYPH(2, 16, 1,  6, 0),
    PROMPT_GLYPH(2, 17, 1, 10, 0),
    PROMPT_GLYPH(2,  0, 2, 10, 0),
    PROMPT_GLYPH(2,  1, 2, 10, 0),
    PROMPT_GLYPH(2,  2, 2, 10, 0),
    PROMPT_GLYPH(2,  3, 2, 10, 0),
    PROMPT_GLYPH(2,  4, 2, 10, 0),
    PROMPT_GLYPH(2,  5, 2, 10, 0),
    PROMPT_GLYPH(2,  6, 2,  7, 0),
    PROMPT_GLYPH(2,  7, 2, 10, 0),
    PROMPT_GLYPH(2,  8, 2, 10, 0),
    PROMPT_GLYPH(2,  9, 2, 10, 0),
    PROMPT_GLYPH(2, 10, 2, 10, 0),
    PROMPT_GLYPH(2, 11, 2, 10, 0),
    PROMPT_GLYPH(2, 12, 2, 10, 2),
    PROMPT_GLYPH(2, 13, 2, 11, 0),
    PROMPT_GLYPH(2, 14, 2, 10, 2),
};
#undef PROMPT_GLYPH
#endif
