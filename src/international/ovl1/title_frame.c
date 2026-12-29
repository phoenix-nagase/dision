#include "ovl1/international_title.h"

extern void initMenuDrawState(void);
extern void linkMenuDrawTable(u_long *);
extern void initMenuAudio(void);
extern void initMenuLabels(void);
extern int drawMenuLabels(int, u_long *);
extern int drawMenuList(int);
extern void updateMenuTrack(void);
extern int titleExitTicks;

extern TitleStep titleExitPage[];
TitleStep *titlePages[9] = {
    titleStartPage, titleLanguagePage, titleScreenPage, titleChoicePage, titleDifficultyPage,
    titleCardPage, titleExitPage, titleDifficultyPage, titlePromptPage
};
u8 titleNextPage[9] = {255, 2, 3, 255, 6, 255, 255, 6, 2};
u8 titlePreviousPage[9] = {255, 255, 255, 2, 3, 3, 255, 5, 255};

int stepTitlePage(void)
{
    switch (titlePages[titleFrame->page][titleFrame->step]()) {
    case 1:
        titleFrame->step++;
        break;
    case 0x10:
        titleFrame->page = 0;
        titleFrame->step = 0;
        break;
    case 0x40:
        titleFrame->page = 0;
        titleFrame->step = 0;
        break;
    case 0x100:
        titleFrame->previous = titleFrame->page;
        titleFrame->step = 0;
        if (titleFrame->page == 0) {
#ifdef REGION_EUR
            if (DISPLAY->menuModeFlags & 1)
                titleFrame->page = 2;
            else
                titleFrame->page = 1;
#else
            titleFrame->page = 2;
#endif
        } else if (titleFrame->page == 3) {
            switch (titleFrame->selection) {
            case 0:
                titleFrame->page = 4;
                break;
            case 1:
                titleFrame->page = 5;
                break;
            case 2:
                DISPLAY->menuReopenFlags |= 16;
                titleFrame->page = 6;
                break;
            }
        } else if (titleFrame->page == 5) {
            switch (titleFrame->choice) {
            case 6:
                titleFrame->page = 7;
                break;
            case 7:
                DISPLAY->menuModeFlags |= 16;
                titleFrame->page = 6;
                break;
            default:
                titleFrame->page = 6;
                break;
            }
        } else if (titleNextPage[titleFrame->page] != 255) {
            titleFrame->page = titleNextPage[titleFrame->page];
        }
        break;
    case 0x200:
        titleFrame->step = 0;
        if (titlePreviousPage[titleFrame->page] == 254)
            titleFrame->page = titleFrame->previous;
        else if (titlePreviousPage[titleFrame->page] != 255)
            titleFrame->page = titlePreviousPage[titleFrame->page];
        break;
    case 4:
        return 0x60000003;
    case 8:
        DISPLAY->returnSceneIndex = 4;
        DISPLAY->menuReopenFlags |= 2;
        DISPLAY->savedMissionSlot = DISPLAY->missionSlot;
        DISPLAY->savedStageEntryId = DISPLAY->stageEntryId;
#ifdef REGION_EUR
        DISPLAY->menuStreamIndex = 0;
#endif
        return 0x60000005;
    }
    return 0;
}

int initTitleFrame(void)
{
    displayControl->displayMode = 1;
    displayControl->vsyncMode = 0;
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 9;
    titleFrame = allocResidentBytes(sizeof(TitleFrame));
    titleFrame->page = 0;
    titleFrame->step = 0;
    titleFrame->previous = 0;
    titleFrame->selection = 0;
    titleFrame->choice = 0;
    titleFrame->fA = 0;
    DISPLAY->menuModeFlags &= ~0x10;
    if (!DISPLAY->menuModeFlags) {
        DISPLAY->menuReopenFlags = 1;
    } else if (DISPLAY->menuReopenFlags & 2) {
        titleFrame->page = 0;
        DISPLAY->menuReopenFlags &= ~2;
        DISPLAY->missionSlot = DISPLAY->savedMissionSlot;
        DISPLAY->stageEntryId = DISPLAY->savedStageEntryId;
    } else if (DISPLAY->menuReopenFlags & 4) {
        titleFrame->page = 8;
        DISPLAY->menuReopenFlags &= ~4;
    }
    initMenuSaveState(0, 0);
    initMenuDrawState();
    bindMenuDrawList(0);
    initMenuAudio();
    initMenuLabels();
    return 0x4000000;
}

int titleReady(void)
{
    return 0x4000000;
}

void linkTitleFrame(void)
{
    titleFrame->ot = titleFrame->tables[DISPLAY->displayBufferIndex];
    titleFrame->packet = (int)titleFrame->buffers[DISPLAY->displayBufferIndex];
    ClearOTagR(titleFrame->ot, 16);
    setaddr(titleFrame->ot, getaddr(DISPLAY->sceneOrderingTableSlot));
    setaddr(DISPLAY->sceneOrderingTableSlot, &titleFrame->ot[15]);
    linkMenuDrawTable(titleFrame->ot + 15);
}

int runTitleFrame(void)
{
    int result;

    linkTitleFrame();
    result = stepTitlePage();
    if (result)
        return result;
    titleFrame->packet = drawMenuList(titleFrame->packet);
    titleFrame->packet = drawMenuLabels(titleFrame->packet, titleFrame->ot);
    setSmallMenuEntryValue(1, DISPLAY->vsyncTick * 64);
    setSmallMenuEntryValue(2, -DISPLAY->vsyncTick * 64);
    if (DISPLAY->input.deviceKind & 0x10)
        setMenuDrawValue(120, 1);
    else
        setMenuDrawValue(120, 0);
    updateMenuTrack();
    return 0;
}

int startTitleExit(void)
{
    titleExitTicks = 0;
    selectMenuDrawList(0);
    clearMenuLabels();
    return 1;
}

int finishTitleExit(void)
{
    if (titleExitTicks < 3) {
        titleExitTicks++;
        return 0;
    }
    resetMenuTrack();
    closeMenuCardEventHandles();
    DISPLAY->menuReopenFlags |= 16;
    return 4;
}

TitleStep titleHandlers[] = {initTitleFrame, runTitleFrame};
TitleStep titleExitPage[] = {startTitleExit, finishTitleExit};

extern TitleLoad titleLoadState;
TitleLoad *titleLoad = &titleLoadState;
