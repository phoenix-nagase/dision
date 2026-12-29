#include "ovl1/international_title.h"
#include "ovl2/international_card.h"
#include "psyq/string.h"

typedef struct {
    int step, card, load, language, ticks;
} TitleStart;

typedef struct {
    int step, phase, load;
} TitlePrompt;

extern TitleStart *titleStart;
extern TitlePrompt *titlePrompt;
extern TitleStep titleStartSteps[], titleCardSteps[], titleLoadSteps[], titlePromptSteps[];
extern char *titleLoadText[], *titlePromptText[];
extern void pollTitleCardPorts(void);
extern void restoreMenuSaveLanguage(void);
extern void setMenuDrawOffset(int, int, int);
extern void pulseMenuDrawColor(int, CVECTOR *, CVECTOR *);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);

void resetTitleRecords(void)
{
    MenuRecords *r = MENU_RECORDS;
    int i;

    for (i = 0; i < 60; i++) {
        r->bestFrames[3][i] = 45000;
        r->bestFrames[2][i] = 45000;
        r->bestFrames[1][i] = 45000;
        r->bestFrames[0][i] = 45000;
        r->bestRank[3][i] = 0;
        r->bestRank[2][i] = 0;
        r->bestRank[1][i] = 0;
        r->bestRank[0][i] = 0;
    }
    r->flags = 0;
    r->selectedSaveSlot = 0;
    r->menuCrashTotal = 0;
    r->totalDebriefEvents = 0;
    r->totalMissionFrames = 0;
    r->savedMissionFrames = 0;
}

int startTitleSlide(void)
{
    titleStart->ticks = 25;
    setMenuDrawOffset(1, -500, 0);
    return 1;
}

int stepTitleLoad(void)
{
    int load, card;

    if (titleStart->ticks > 0) {
        titleStart->ticks--;
        setMenuDrawOffset(1, -titleStart->ticks * 20, 0);
    } else {
        titleFrame->packet = drawMenuText(19, titleLoadText[titleStart->language], titleFrame->ot,
                                          titleFrame->packet, 200, 380, 0x808080);
    }
    load = titleLoadSteps[titleStart->load]();
    if (load & 1)
        titleStart->load++;
    pollTitleCardPorts();
    card = titleCardSteps[titleStart->card]();
    if (card & 1)
        titleStart->card++;
    else if (card & 4)
        titleStart->card = 7;
    if (load & 2) {
        if (card & 2) {
            restoreMenuSaveLanguage();
            return 1;
        }
        if (card & 4)
            return 2;
    }
    return 0;
}

int finishTitleStart(void)
{
    return 2;
}

int initTitleStart(void)
{
    titleStart->step = titleStart->card = titleStart->load = 0;
    if (!(DISPLAY->menuModeFlags & 1)) {
        resetTitleRecords();
        titleStart->language = 0;
    } else {
        titleStart->language = DISPLAY->languageId;
    }
    selectMenuDrawList(0);
    setTitleList(3);
    return 1;
}

int stepTitleStart(void)
{
    int result = titleStartSteps[titleStart->step]();

    if (result & 1)
        titleStart->step++;
    if (result & 2) {
        bindTitleList();
#ifdef REGION_USA
        DISPLAY->menuModeFlags |= 1;
#endif
        return 0x100;
    }
    return 0;
}

int advanceTitlePrompt(void)
{
    return 1;
}

int pollTitleLoad(void)
{
    int result = titleLoadSteps[titlePrompt->load]();

    if (result & 1)
        titlePrompt->load++;
    if (result & 2)
        return 1;
    return 0;
}

int finishTitlePrompt(void)
{
    return 2;
}

int initTitlePrompt(void)
{
    titlePrompt->load = 0;
    selectMenuDrawList(0);
    setTitleList(2);
    return 1;
}

int stepTitlePrompt(void)
{
    int result;

    titleFrame->packet = drawMenuText(19, titlePromptText[DISPLAY->languageId], titleFrame->ot,
                                      titleFrame->packet, 232, 140, 0x808080);
    result = titlePromptSteps[titlePrompt->step]();
    if (result & 1)
        titlePrompt->step++;
    if (result & 2) {
        bindTitleList();
        return 0x100;
    }
    {
        CVECTOR color = {0, 232, 224, 0};
        CVECTOR b = {0};
        pulseMenuDrawColor(120, &color, &b);
    }
    return 0;
}

extern TitleStart titleStartState;
TitleStart *titleStart = &titleStartState;
TitleStep titleStartSteps[] = {startTitleSlide, stepTitleLoad, finishTitleStart};
TitleStep titleStartPage[] = {initTitleStart, stepTitleStart};

extern TitlePrompt titlePromptState;
TitlePrompt *titlePrompt = &titlePromptState;
TitleStep titlePromptSteps[] = {advanceTitlePrompt, pollTitleLoad, finishTitlePrompt};
TitleStep titlePromptPage[] = {initTitlePrompt, stepTitlePrompt};
