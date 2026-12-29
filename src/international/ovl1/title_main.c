#include "ovl1/international_title.h"
#include "ovl2/international_card.h"

typedef struct {
    int step, frame, ticks;
} TitleScreen;

typedef struct {
    int selection, count;
} TitleChoices;

extern TitleScreen *titleScreen;
extern TitleChoices *titleChoices;
extern int (*titleScreenSteps[])(void);
extern void enableMenuLabel(int, int);
extern void pulseMenuDrawColor(int, CVECTOR *, CVECTOR *);
extern int playGameSample(int);
extern void setMenuTrack(int);
extern void enableMenuTrack(void);
extern void setMenuLabelFont(int, int);

int fadeTitleScreen(void)
{
    int level;
    DR_MODE *mode;
    TILE *tile;

    clearMenuLabels();
    enableMenuLabel(0, 1);
    selectMenuDrawList(3);
    level = (25 - titleScreen->frame) * 255 / 25;
    mode = (DR_MODE *)titleFrame->packet;
    titleFrame->packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 0, 0);
    addPrim(titleFrame->ot, mode);
    tile = (TILE *)titleFrame->packet;
    titleFrame->packet += sizeof(TILE);
    setTile(tile);
    setSemiTrans(tile, 1);
    tile->b0 = tile->g0 = tile->r0 = level;
    tile->y0 = tile->x0 = 0;
    tile->w = 320;
    tile->h = 511;
    addPrim(titleFrame->ot, tile);
    mode = (DR_MODE *)titleFrame->packet;
    titleFrame->packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 64, 0);
    addPrim(titleFrame->ot, mode);
    if (titleScreen->frame < 25) {
        titleScreen->frame++;
        return 0;
    }
    return 1;
}

int waitTitleStart(void)
{
#ifdef REGION_USA
    if ((MENU_RECORDS->flags & 4) && (DISPLAY->input.held & 0x340) == 0x340) {
        DISPLAY->menuStreamIndex = 3;
        return 2;
    }
#endif
    if (DISPLAY->input.pressed & 0x40) {
        playGameSample(88);
        return 4;
    }
    if (titleScreen->ticks < 0) {
#ifdef REGION_USA
        DISPLAY->menuStreamIndex = 0;
#endif
        return 2;
    }
    titleScreen->ticks--;
    return 0;
}

void setTitleRankValues(void)
{
    MenuRecords *r = MENU_RECORDS;
    int i, rank;

    for (i = 0; i < 36; i++) {
        rank = r->bestRank[0][i + 1];
        if (rank == 0)
            rank = 5;
        setMenuDrawValue(i + 1, rank);
        rank = r->bestRank[1][i + 1];
        if (rank == 0)
            rank = 5;
        setMenuDrawValue(i + 37, rank);
        rank = r->bestRank[2][i + 1];
        if (rank == 0)
            rank = 5;
        setMenuDrawValue(i + 73, rank);
    }
}

int initTitleScreen(void)
{
    titleScreen->step = 0;
    titleScreen->frame = 0;
    selectMenuDrawList(0);
    clearMenuLabels();
#ifdef REGION_USA
    titleScreen->ticks = 600;
#else
    titleScreen->ticks = 1000;
#endif
    setTitleRankValues();
    return 1;
}

int stepTitleScreen(void)
{
    int result = titleScreenSteps[titleScreen->step]();

    if (result & 1)
        titleScreen->step++;
    else if (result & 4)
        return 0x100;
    else if (result & 2) {
        closeMenuCardEventHandles();
        return 8;
    }
    {
        CVECTOR a = {248, 152, 24, 0};
        CVECTOR b = {248, 248, 240, 0};
        pulseMenuDrawColor(120, &a, &b);
    }
    return 0;
}

void drawTitleChoices(void)
{
    int flags = DISPLAY->menuModeFlags;

    switch (titleChoices->selection) {
    case 0:
        setMenuDrawValue(1, 1);
        setMenuLabelFont(12, 2);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(13, 3);
        if (flags & 2) {
            setMenuDrawValue(3, 2);
            setMenuLabelFont(14, 3);
        } else {
            setMenuDrawValue(3, 3);
            setMenuLabelFont(14, 4);
        }
        break;
    case 1:
        setMenuDrawValue(1, 2);
        setMenuLabelFont(12, 3);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(13, 2);
        if (flags & 2) {
            setMenuDrawValue(3, 2);
            setMenuLabelFont(14, 3);
        } else {
            setMenuDrawValue(3, 3);
            setMenuLabelFont(14, 4);
        }
        break;
    case 2:
        setMenuDrawValue(1, 2);
        setMenuLabelFont(12, 3);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(13, 3);
        setMenuDrawValue(3, 1);
        setMenuLabelFont(14, 2);
        break;
    }
}

int initTitleChoices(void)
{
    int flags = DISPLAY->menuModeFlags;

    selectMenuDrawList(4);
    clearMenuLabels();
    enableMenuLabel(1, 1);
    enableMenuLabel(12, 1);
    enableMenuLabel(13, 1);
    enableMenuLabel(14, 1);
    titleChoices->selection = titleFrame->selection;
    titleChoices->count = (flags & 2) ? 3 : 2;
    drawTitleChoices();
    setMenuDrawValue(4, 1);
    setMenuDrawValue(5, 1);
#ifdef REGION_USA
    setMenuTrack(2083);
#else
    setMenuTrack(2076);
#endif
    enableMenuTrack();
    return 1;
}

int stepTitleChoices(void)
{
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        resetMenuTrack();
        return 0x200;
    }
    if (DISPLAY->input.pressed & 16) {
        titleFrame->selection = titleChoices->selection;
        playGameSample(60);
        return 0x100;
    }
    if (DISPLAY->input.pressedOrRepeat & 1) {
        if (titleChoices->selection > 0) {
            titleChoices->selection--;
            playGameSample(61);
        }
    } else if (DISPLAY->input.pressedOrRepeat & 2) {
        if (titleChoices->selection < titleChoices->count - 1) {
            titleChoices->selection++;
            playGameSample(61);
        }
    }
    drawTitleChoices();
    return 0;
}

extern TitleScreen titleScreenState;
TitleScreen *titleScreen = &titleScreenState;
TitleStep titleScreenSteps[] = {fadeTitleScreen, waitTitleStart};
TitleStep titleScreenPage[] = {initTitleScreen, stepTitleScreen};

extern TitleChoices titleChoiceState;
TitleChoices *titleChoices = &titleChoiceState;
TitleStep titleChoicePage[] = {initTitleChoices, stepTitleChoices};
