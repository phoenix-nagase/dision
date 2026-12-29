#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "psyq/string.h"

typedef struct {
    int flags;
    short difficulty, index;
    int last;
    short stages, options;
    int frames;
} MenuPage7;

extern MenuPage7 *menuPage7;
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);
extern int menuMissionIndex(int);
extern void uploadMenuTim(s32 **, int, int, RECT *, int);
extern void func_800DB150(int);
extern void retractMenuPathSprites(void);
extern void startMenuPathSprites(void);
extern void pulseMenuDrawColor(int, CVECTOR *, CVECTOR *);
#define DISPLAY ((GameDisplayState *)gameDisplayState)

int initMenuPage7(void)
{
    MenuRecords *records;
    int i;

    menuPage7->frames = 25;
    setMenuDrawOffset(2, 0, -625);
    setMenuDrawOffset(3, 625, 0);
    setMenuDrawOffset(4, -625, 0);
    playGameSample(0x5A);
    if (DISPLAY->menuModeFlags & 0x10) {
        menuPage7->index = 1;
        menuPage7->last = 36;
        menuPage7->difficulty = 0;
        menuPage7->flags = 1;
        selectMenuDrawList(9);
    } else {
        menuPage7->difficulty = DISPLAY->difficulty;
        menuPage7->index = menuMissionIndex(DISPLAY->missionSlot);
        menuPage7->last = menuPage7->index;
        menuPage7->flags = 0;
        selectMenuDrawList(8);
    }
    records = MENU_RECORDS;
    menuPage7->stages = 0;
    for (i = 0; i < 64; i++)
        if (records->stageEntryFlags[i] == 1)
            menuPage7->stages++;
    menuPage7->options = 0;
    for (i = 0; i < 16; i++)
        if (records->stageOptionFlags[i] == 1)
            menuPage7->options++;
    uploadMenuTim(menuFrame->f200A4, menuPage7->index - 1, 0x1480, 0, 0);
    return 1;
}

int enterMenuPage7(void)
{
    int frame = menuPage7->frames;

    setMenuDrawOffset(2, 0, -frame * frame);
    setMenuDrawOffset(3, frame * frame, 0);
    setMenuDrawOffset(4, -frame * frame, 0);
    func_800DB150(frame);
    retractMenuPathSprites();
    if (frame > 0)
        menuPage7->frames--;
    else
        return 1;
    return 0;
}

int stepMenuPage7(void)
{
    func_800DB150(0);
    {
        CVECTOR color = {248, 248, 240, 0};
        CVECTOR b = {0};
        pulseMenuDrawColor(120, &color, &b);
    }
    if (DISPLAY->input.pressed & 0x20) {
        playGameSample(0x3B);
        playGameSample(0x5B);
        return 1;
    }
    if (DISPLAY->input.pressedOrRepeat & 8) {
        if (menuPage7->index < menuPage7->last) {
            menuPage7->index++;
            menuPage7->flags |= 2;
            playGameSample(0x3D);
        }
    } else if (DISPLAY->input.pressedOrRepeat & 4) {
        if (menuPage7->index > 1) {
            menuPage7->index--;
            menuPage7->flags |= 2;
            playGameSample(0x3D);
        }
    } else if (menuPage7->flags & 1) {
        if (DISPLAY->input.pressed & 2) {
            if (menuPage7->difficulty < 2) {
                menuPage7->difficulty++;
                playGameSample(0x3D);
            }
        } else if (DISPLAY->input.pressed & 1) {
            if (menuPage7->difficulty > 0) {
                menuPage7->difficulty--;
                playGameSample(0x3D);
            }
        }
    }
    if (menuPage7->flags & 2) {
        uploadMenuTim(menuFrame->f200A4, menuPage7->index - 1, 0x1480, 0, 0);
        menuPage7->flags &= ~2;
    }
    return 0;
}

int exitMenuPage7(void)
{
    int frame = menuPage7->frames;

    setMenuDrawOffset(2, 0, -frame * frame);
    setMenuDrawOffset(3, frame * frame, 0);
    setMenuDrawOffset(4, -frame * frame, 0);
    func_800DB150(frame);
    if (frame < 25)
        menuPage7->frames++;
    else {
        startMenuPathSprites();
        return 0x200;
    }
    return 0;
}

int (*menuPage7Steps[4])(void) = {initMenuPage7, enterMenuPage7, stepMenuPage7, exitMenuPage7};
