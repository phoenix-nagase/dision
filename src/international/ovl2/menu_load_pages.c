#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "psyq/string.h"

typedef struct {
    short phase, step;
    int frames;
} MenuLoadPage;

typedef int (*MenuLoadStep)(void);
extern MenuLoadStep *menuLoadSteps[];
extern MenuLoadPage *menuPage14, *menuPage15, *menuPage13;
extern char *menuPage15Labels[], *menuPage13Labels[];

extern void setMenuLoadList(int);
extern int playGameSample(int);
extern void getMenuLoadProgress(int *, int *);
extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern void bindCommonMenuList(void);
extern void saveMenuTextures(void);
extern void pulseMenuDrawColor(int, CVECTOR *, CVECTOR *);
extern void unlockMenuLoadout(int);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern void setMenuClearColor(int, int, int);
extern int menuMissionIndex(int);
extern int menuMissionSlot(int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)

int initMenuPage14(void)
{
    menuPage14->step = 0;
    menuPage14->phase = 0;
    setMenuLoadList(3);
    playGameSample(0x56);
    return 1;
}

int stepMenuPage14(void)
{
    MenuRecords *records = MENU_RECORDS;
    int total, done;
    int width, level, i, result;
    TILE *bar;

    getMenuLoadProgress(&total, &done);
    width = 0;
    if (total)
        width = done * 115 / total;
    bar = (TILE *)menuFrame->packet;
    menuFrame->packet += sizeof(TILE);
    setTile(bar);
    bar->r0 = 0xE5;
    bar->g0 = 0xE5;
    bar->b0 = 0xD5;
    bar->x0 = 192;
    bar->y0 = 420;
    bar->w = width;
    bar->h = 6;
    addPrim(menuFrame->ot, bar);
    if (!total)
        level = 0;
    else
        level = (done - 1) * 7 / total;
    for (i = 0; i < 6; i++) {
        if (i < level)
            setMenuDrawValue(i + 1, 1);
        else
            setMenuDrawValue(i + 1, 0);
    }
    setMenuDrawValue(7, level);
    result = menuLoadSteps[menuPage14->phase][menuPage14->step]();
    if (result & 1) {
        menuPage14->step++;
    } else if (result & 2) {
        menuPage14->step = 0;
        menuPage14->phase++;
    } else if (result & 4) {
        if (DISPLAY->missionSlot == 1) {
            records->slotEntryFlags[1] = 1;
            records->stageEntryFlags[1] = 1;
            unlockMenuLoadout(1);
        }
        bindCommonMenuList();
        return 0x100;
    }
    return 0;
}

static inline void slideMenuPage15(int x)
{
    /* FAKE(asm): both calls leave the third coordinate in a2 untouched. */
    register int y __asm__("$6");
    __asm__("" : "=r"(y));
    setMenuDrawOffset(1, x, y);
}

int initMenuPage15(void)
{
    menuPage15->step = 0;
    menuPage15->phase = 0;
    setMenuLoadList(5);
    menuPage15->frames = 25;
    slideMenuPage15(-500);
    return 1;
}

int stepMenuPage15(void)
{
    int result;

    if (menuPage15->frames > 0) {
        menuPage15->frames--;
        slideMenuPage15(-menuPage15->frames * 20);
    } else {
        menuFrame->packet = drawMenuText(19, menuPage15Labels[DISPLAY->languageId],
                                          menuFrame->ot, menuFrame->packet, 200, 380, 0x808080);
    }
    result = menuLoadSteps[menuPage15->phase][menuPage15->step]();
    if (result & 1) {
        menuPage15->step++;
    } else if (result & 2) {
        menuPage15->step = 0;
        menuPage15->phase++;
    } else if (result & 4) {
        bindCommonMenuList();
        setMenuClearColor(143, 135, 83);
        if (DISPLAY->menuModeFlags & 0x10)
            saveMenuTextures();
        return 0x100;
    }
    return 0;
}

int initMenuPage13(void)
{
    menuPage13->step = 0;
    menuPage13->phase = 0;
    setMenuLoadList(4);
    DISPLAY->missionSlot = menuMissionSlot(menuMissionIndex(DISPLAY->missionSlot));
#ifdef REGION_USA
    DISPLAY->missionCrashes[menuMissionIndex(DISPLAY->missionSlot)] += (s16)DISPLAY->stageCrashCount;
    DISPLAY->menuCrashTotal += (s16)DISPLAY->stageCrashCount;
    DISPLAY->stageCrashCount = 0;
#endif
    return 1;
}

int stepMenuPage13(void)
{
    int result;

    menuFrame->packet = drawMenuText(19, menuPage13Labels[DISPLAY->languageId],
                                      menuFrame->ot, menuFrame->packet, 200, 150, 0x808080);
    result = menuLoadSteps[menuPage13->phase][menuPage13->step]();
    if (result & 1) {
        menuPage13->step++;
    } else if (result & 2) {
        menuPage13->step = 0;
        menuPage13->phase++;
    } else if (result & 4) {
        bindCommonMenuList();
        return 0x100;
    }
    {
        CVECTOR color = {0, 232, 224, 0};
        CVECTOR b = {0};
        pulseMenuDrawColor(120, &color, &b);
    }
    return 0;
}

extern MenuLoadPage menuPage14State, menuPage15State, menuPage13State;

MenuLoadPage *menuPage14 = &menuPage14State;
MenuLoadStep menuPage14Steps[2] = {initMenuPage14, stepMenuPage14};
MenuLoadPage *menuPage15 = &menuPage15State;
MenuLoadStep menuPage15Steps[2] = {initMenuPage15, stepMenuPage15};
MenuLoadPage *menuPage13 = &menuPage13State;
MenuLoadStep menuPage13Steps[2] = {initMenuPage13, stepMenuPage13};
