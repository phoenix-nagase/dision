#include "ovl1/international_title.h"
#include "ovl2/international_card.h"

typedef struct {
    int step, value;
} TitleDifficulty;

extern TitleDifficulty *titleDifficulty;
extern int (*titleDifficultySteps[])(void);
extern int playGameSample(int);
extern void setMenuLabelFont(int, int);
extern void enableMenuLabel(int, int);

void resetTitleSlotRecords(void)
{
    MenuRecords *r = MENU_RECORDS;
    int i;

    for (i = 0; i < 60; i++) {
        r->lastRank[i] = 0;
        r->lastFrames[i] = 45000;
        r->missionCrashes[i] = 0;
        r->lastDebriefEventCount[i] = 0;
    }
    for (i = 0; i < 24; i++)
        r->slotEntryFlags[i] = 0;
    r->slotEntryFlags[1] = 1;
    r->totalMissionFrames = 0;
}

int advanceTitleDifficulty(void)
{
    return 1;
}

int selectTitleDifficulty(void)
{
    int i;

    if (DISPLAY->input.pressed & 16) {
        playGameSample(60);
        return 1;
    }
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 4;
    }
    if (DISPLAY->input.pressed & 2) {
        if (titleDifficulty->value < 2) {
            titleDifficulty->value++;
            playGameSample(61);
        }
    } else if (DISPLAY->input.pressed & 1) {
        if (titleDifficulty->value > 0) {
            titleDifficulty->value--;
            playGameSample(61);
        }
    }
    for (i = 0; i < 3; i++) {
        setMenuDrawValue(i + 1, 2);
        setMenuLabelFont(i + 24, 3);
    }
    setMenuDrawValue(titleDifficulty->value + 1, 1);
    setMenuLabelFont(titleDifficulty->value + 24, 2);
    return 0;
}

int commitTitleDifficulty(void)
{
    DISPLAY->difficulty = titleDifficulty->value;
    /* Both calls here and in initTitleDifficulty reserve v0 as for
     * an implicit int return. Neither caller uses the result. */
    ((int (*)(void))resetTitleSlotRecords)();
    DISPLAY->missionSlot = 1;
    return 2;
}

int initTitleDifficulty(void)
{
    selectMenuDrawList(4);
    setMenuDrawValue(5, 3);
    clearMenuLabels();
    enableMenuLabel(10, 1);
    enableMenuLabel(24, 1);
    enableMenuLabel(25, 1);
    ((int (*)(int, int))enableMenuLabel)(26, 1);
    MENU_RECORDS->selectedSaveSlot = 6;
    return 1;
}

int stepTitleDifficulty(void)
{
    int result = titleDifficultySteps[titleDifficulty->step]();

    if (result & 1)
        titleDifficulty->step++;
    if (result & 2)
        return 0x100;
    if (result & 4)
        return 0x200;
    return 0;
}

extern TitleDifficulty titleDifficultyState;
TitleDifficulty *titleDifficulty = &titleDifficultyState;
TitleStep titleDifficultySteps[] = {advanceTitleDifficulty, selectTitleDifficulty, commitTitleDifficulty};
TitleStep titleDifficultyPage[] = {initTitleDifficulty, stepTitleDifficulty};
