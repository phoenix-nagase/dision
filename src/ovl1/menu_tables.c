#include "common.h"
#include "ovl1/menu_draw.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

u8 menuGlyphWidths4[96] = {
    8, 15, 16, 15, 15, 16, 15, 15, 15, 15, 15, 6, 10, 6, 11, 15,
    12, 15, 15, 15, 15, 15, 13, 15, 15, 6, 6, 15, 15, 15, 16, 15,
    15, 14, 15, 15, 12, 12, 15, 15, 7, 11, 16, 12, 15, 15, 14, 15,
    15, 14, 15, 14, 14, 16, 15, 16, 14, 13, 9, 13, 9, 16, 12, 15,
    14, 14, 15, 14, 15, 10, 15, 15, 7, 9, 15, 7, 16, 14, 14, 14,
    14, 11, 14, 11, 15, 16, 16, 14, 14, 12, 15, 15, 15, 15, 15, 15,
};

u8 menuGlyphWidths3[96] = {
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 3, 5, 2, 7, 6,
    6, 6, 6, 6, 6, 6, 6, 5, 7, 3, 3, 7, 7, 7, 7, 7,
    6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 6, 5, 7, 6, 6, 5,
    7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 4, 6, 4, 7, 7, 7,
    6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 6, 5, 6, 5, 6, 6,
    6, 5, 6, 6, 6, 6, 7, 6, 7, 7, 7, 7, 7, 7, 7, 7,
};

void titleMenuCallbackNoOp(void);
Ovl1Handler titleNoOpCallback = titleMenuCallbackNoOp;

u8 menuStageDiscMask[60] = {
    3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 3, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 3, 2, 2, 2, 2, 1, 2, 2, 1, 1, 3,
};

extern MenuDiscCheck menuDiscCheckState;
MenuDiscCheck *menuDiscCheck = &menuDiscCheckState;

s32 resetMenuDiscCheck(void);
s32 checkMenuStageDisc(void);
s32 waitForMenuDiscPhaseThree(void);
s32 resumeMenuDiscCheck(void);
s32 (*menuDiscCheckSteps[4])(void) = {
    resetMenuDiscCheck, checkMenuStageDisc, waitForMenuDiscPhaseThree, resumeMenuDiscCheck,
};

s32 allowMenuDraw(void);
s32 expandMenuRectInTwoStages(void);
s32 isMenuTransitionFullyOpen(void);
s32 expandMenuRectHorizontally(void);
s32 (*menuDrawFilters[4])(void) = {
    allowMenuDraw, expandMenuRectInTwoStages, isMenuTransitionFullyOpen, expandMenuRectHorizontally,
};

MenuCommandHandler menuCommandHandlers[7] = {
    appendMenuTile, appendMenuSprite, appendMenuTexturePageMode, appendMenuTexturedQuad,
    appendMenuDrawArea, setMenuDrawState, appendMenuLine,
};

void menuPageNoOp(void);
void drawIntroMenuOptions(void);
void menuPage10NoOp(void);
void drawKeyboardPage(void);
void menuPage12NoOp(void);
void menuPage13NoOp(void);
void menuPage14NoOp(void);
void menuPage17NoOp(void);
void menuPage18NoOp(void);
void menuPage19NoOp(void);
Ovl1Handler menuPageCallbacks[32] = {
    menuPageNoOp, menuPageNoOp, menuPageNoOp, menuPageNoOp,
    menuPageNoOp, menuPageNoOp, menuPageNoOp, drawIntroMenuOptions,
    menuPageNoOp, menuPageNoOp, menuPage10NoOp, drawKeyboardPage,
    menuPage12NoOp, menuPage13NoOp, menuPage14NoOp, menuPageNoOp,
    menuPageNoOp, menuPage17NoOp, menuPage18NoOp, menuPage19NoOp,
    menuPageNoOp, menuPageNoOp, menuPageNoOp, menuPageNoOp,
    menuPageNoOp, menuPageNoOp, menuPageNoOp, menuPageNoOp,
    menuPageNoOp, menuPageNoOp, menuPageNoOp, menuPageNoOp,
};
