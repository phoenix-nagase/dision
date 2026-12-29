#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    short phase, step;
    int f4, difficulty, flags;
} MenuDifficultyPage;

typedef int (*MenuPageStep)(void);
extern MenuDifficultyPage *menuDifficultyPage;
extern MenuPageStep *menuDifficultyHandlers[];
extern int menuMissionIndex(int);
extern int drawMenuPanel(int, int, int);
extern void uploadMenuTim(s32 **, int, int, RECT *, int);
extern void setMenuDrawValue(int, int);
extern RECT menuBackupRects[3][2];
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
#define DISPLAY ((GameDisplayState *)gameDisplayState)

int initMenuDifficultyPage(void)
{
    int i = 0;
    int index = menuMissionIndex(DISPLAY->missionSlot);

    menuFrame->packet = drawMenuPanel(menuFrame->packet, 0, 1);
    uploadMenuTim(menuFrame->f200A4, index - 1, 0x1480, 0, 1);
    setMenuDrawValue(1, 3);
    setMenuDrawValue(2, 4);
    setMenuDrawValue(3, 4);
    setMenuDrawValue(4, 4);
    menuDifficultyPage->step = 0;
    menuDifficultyPage->phase = 0;
    menuDifficultyPage->flags = 0;
    menuDifficultyPage->difficulty = DISPLAY->difficulty;
    for (; i < 3; i++) {
        LoadImage(&menuBackupRects[i][0], menuFrame->images[i]);
        LoadImage(&menuBackupRects[i][1], menuFrame->palettes[i]);
    }
    DrawSync(0);
    selectMenuDrawList(11);
    /* The initial unselected value always goes to entry 6 on both discs. */
    for (i = 0; i < 3; i++) {
        if (menuDifficultyPage->difficulty == i)
            setMenuDrawValue(i + 5, 1);
        else
            setMenuDrawValue(6, 2);
    }
    clearMenuLabels();
    enableMenuLabel(185, 1);
    return 1;
}

int stepMenuDifficultyPage(void)
{
    int result, i;

    menuFrame->packet = drawMenuPanel(menuFrame->packet, 0, 1);
    result = menuDifficultyHandlers[menuDifficultyPage->phase][menuDifficultyPage->step]();
    if (result & 1) {
        menuDifficultyPage->step++;
    } else if (result & 2) {
        menuDifficultyPage->step = 0;
        menuDifficultyPage->phase++;
    } else if (result & 4) {
        if (menuDifficultyPage->flags & 1)
            return 0x100;
        return 0x200;
    }
    for (i = 0; i < 3; i++) {
        if (menuDifficultyPage->difficulty == i)
            setMenuDrawValue(i + 5, 1);
        else
            setMenuDrawValue(i + 5, 2);
    }
    return 0;
}

int (*menuPage6Steps[2])(void) = {initMenuDifficultyPage, stepMenuDifficultyPage};
