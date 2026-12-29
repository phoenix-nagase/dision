#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

#include "ovl2/international_menu_page1.h"

typedef int (*MenuPageStep)(void);
extern MenuPageStep *menuPage1Handlers[];
extern void (*menuPageCommands[])(MenuPageCommand *);
extern int menuResultLineCount(int, s32 *);
extern void resetMenuPageItems(void);
extern void resetMenuPageObjects(void);
extern void resetMenuPageCounters(void);
extern void setMenuDrawColor(int, int, int, int);
extern void clearMenuLabels(void);
extern void setMenuDrawValue(int, int);
extern void setMenuTrack(int);
extern void enableMenuTrack(void);
extern void resetMenuTrack(void);
extern void fadeMenuTrailVoices(int, int);
extern void startMenuPathSprites(void);
extern void retractMenuPathSprites(void);
extern u_long *getMenuDrawTable(void);
extern int drawMenuMapInset(int, u_long *);
#define DISPLAY ((GameDisplayState *)gameDisplayState)
#define PAGE menuPage1

int initMenuPage1(void)
{
    MenuPage1 *page = PAGE;
    MenuPageCommand *commands = (MenuPageCommand *)menuFrame->briefingCommands;

    page->time = 0;
    page->objectCount = 0;
    page->flags = 0;
    page->lineFrame = 0;
    page->lineIndex = 0;
    page->command = commands;
    PAGE->lineCount = menuResultLineCount(2, menuFrame->resultText);
    PAGE->panelFrame = 0;
    PAGE->bottomOffset = 625;
    PAGE->topOffset = -625;
    PAGE->step = 0;
    PAGE->phase = 0;
    PAGE->targetTime = -1;
    resetMenuPageItems();
    resetMenuPageObjects();
    resetMenuPageCounters();
    while (PAGE->command->time == -1) {
        menuPageCommands[PAGE->command->opcode](PAGE->command);
        PAGE->command++;
    }
    selectMenuDrawList(3);
    setMenuEntryValue(9, 0);
    setMenuEntryValue(10, 0);
    setMenuDrawColor(120, 128, 128, 128);
    clearMenuLabels();
    setMenuDrawValue(9, 1);
    setMenuDrawValue(11, 1);
#ifdef REGION_USA
    setMenuTrack(0x82E);
#else
    retractMenuPathSprites();
    setMenuTrack(0x827);
#endif
    enableMenuTrack();
    fadeMenuTrailVoices(30, 10);
    return 1;
}

int stepMenuPage1(void)
{
    int result, i;

    PAGE->ot = getMenuDrawTable();
    result = menuPage1Handlers[PAGE->phase][PAGE->step]();
    if (result & 2) {
        PAGE->step++;
    } else if (result & 1) {
        PAGE->step = 0;
        PAGE->phase++;
    } else if (result & 4) {
        startMenuPathSprites();
        resetMenuTrack();
        return 0x100;
    } else if (result & 8) {
        resetMenuTrack();
        fadeMenuTrailVoices(100, 10);
#ifdef REGION_USA
        if (!(DISPLAY->menuModeFlags & 0x10))
            startMenuPathSprites();
#endif
        return 0x200;
    } else if (result & 0x10) {
        PAGE->phase = 3;
        PAGE->step = 0;
    }
    stepMenuMapItems();
    stepMenuMapObjects();
    stepMenuMapOrigin();
    if (!(DISPLAY->input.pressed & 0x40))
        for (i = 0; i < 8; i++)
            drawMenuMapLine(&PAGE->objects[i]);
    menuFrame->packet = drawMenuMap(menuFrame->packet, menuFrame->ot);
    menuFrame->packet = drawMenuMapInset(menuFrame->packet, PAGE->ot + 5);
    return 0;
}

int (*menuPage1Steps[2])(void) = {initMenuPage1, stepMenuPage1};
