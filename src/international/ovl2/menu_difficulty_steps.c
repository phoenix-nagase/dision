#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ace3/resident.h"
#include "ovl2/international_pages.h"

typedef int (*MenuPageStep)(void);
extern MenuDifficultyPage *menuDifficultyPage;
extern RECT menuBackupRects[3][2];
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern MenuPageStep *menuLoadSteps[];

#define PAGE menuDifficultyPage
#define DISPLAY ((GameDisplayState *)gameDisplayState)

int beginMenuDifficulty(void)
{
    if (menuFrame->f200E4 & 1) {
        PAGE->slide = 25;
        setMenuDrawOffset(2, -625, 0);
        playGameSample(90);
    }
    return 1;
}

int openMenuDifficulty(void)
{
    int t;

    if (!(menuFrame->f200E4 & 1))
        return 2;
    if (PAGE->slide > 0) {
        PAGE->slide--;
        t = PAGE->slide;
        setMenuDrawOffset(2, -t * t, 0);
    } else {
        playGameSample(92);
        return 2;
    }
    return 0;
}

int clearMenuDifficultySlide(void)
{
    menuFrame->f200E4 &= ~1;
    return 1;
}

int chooseMenuDifficulty(void)
{
    menuFrame->packet = drawMenuText(8, menuMissions.data.rows[DISPLAY->missionSlot].name,
                                     menuFrame->ot, menuFrame->packet, 56, 214, 0x808080);
    if (DISPLAY->input.pressed & 16) {
        PAGE->flags |= 1;
        DISPLAY->difficulty = PAGE->difficulty;
        menuFrame->f200E4 |= 1;
        playGameSample(60);
        return 2;
    }
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 2;
    }
    if (DISPLAY->input.pressed & 2) {
        if (PAGE->difficulty < 2) {
            playGameSample(61);
            PAGE->difficulty++;
        }
    } else if (DISPLAY->input.pressed & 1) {
        if (PAGE->difficulty > 0) {
            playGameSample(61);
            PAGE->difficulty--;
        }
    }
    return 0;
}

int backupMenuDifficulty(void)
{
    int i;

    if (!(PAGE->flags & 1))
        return 4;
    PAGE->loadStep = 0;
    for (i = 0; i < 3; i++) {
        StoreImage(&menuBackupRects[i][0], menuFrame->images[i]);
        StoreImage(&menuBackupRects[i][1], menuFrame->palettes[i]);
    }
    DrawSync(0);
    setResidentArenaCursor((u32)menuFrame->arenaMark);
    PAGE->slide = 0;
    playGameSample(91);
    return 1;
}

int closeMenuDifficulty(void)
{
    int result;

    if (PAGE->slide >= 25) {
        if (PAGE->flags & 2)
            return 4;
    } else {
        PAGE->slide++;
        setMenuDrawOffset(2, -PAGE->slide * PAGE->slide, 0);
    }
    if (!(PAGE->flags & 2)) {
        result = menuLoadSteps[2][PAGE->loadStep]();
        if (result & 1)
            PAGE->loadStep++;
        else if (result & 2)
            PAGE->flags |= 2;
    }
    return 0;
}

extern MenuDifficultyPage menuDifficultyState;
MenuDifficultyPage *menuDifficultyPage = &menuDifficultyState;
MenuPageStep menuDifficultyOpen[] = {beginMenuDifficulty, openMenuDifficulty};
MenuPageStep menuDifficultyChoose[] = {clearMenuDifficultySlide, chooseMenuDifficulty};
MenuPageStep menuDifficultyClose[] = {backupMenuDifficulty, closeMenuDifficulty};
MenuPageStep *menuDifficultyHandlers[] = {
    menuDifficultyOpen, menuDifficultyChoose, menuDifficultyClose,
};
