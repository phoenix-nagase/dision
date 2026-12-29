#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    short row, bit;
} MenuStageBit;

typedef struct {
    int flags, selection, previous, step, frames, f14;
    u32 f18[32], mask[32];
    MenuStageBit stage;
    int f11C;
} MenuPage0;

extern MenuPage0 *menuPage0;
extern MenuStageBit menuStageBits[];
extern int (*menuPage0Handlers[])(void);
extern int drawMenuPanel(int, int, int);
extern int menuMissionStage(int);
extern void setMenuDrawOffset(int, int, int);
extern void setMenuDrawValue(int, int);
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern int playGameSample(int);
extern void startMenuTrail(void);
extern void startMenuPathSprites(void);
extern void setMenuClearColor(int, int, int);
extern void saveMenuTextures(void);
extern void func_800D4288(void);
extern int func_800D3F40(int, u_long *, int);
extern int func_800D4414(int, u_long *, int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)
#ifdef REGION_USA
#define SLIDE_FRAMES 30
#else
#define SLIDE_FRAMES 25
#endif

int initMenuPage0(void)
{
    int flags = DISPLAY->menuModeFlags;
    int stage, i, frame, j;

    menuPage0->flags = 0;
    menuPage0->previous = menuPage0->selection = menuFrame->selection;
    menuPage0->step = 0;
    menuFrame->packet = drawMenuPanel(menuFrame->packet, menuPage0->selection, 0);
    if (flags & 0x40)
        menuPage0->flags |= 1;
    else if (flags & 0x10) {
        if (menuPage0->selection == 1 || menuPage0->selection == 2)
            menuPage0->flags |= 1;
    } else if (menuPage0->selection != 3)
        menuPage0->flags |= 1;
    menuPage0->f14 = 0;
    for (i = 0; i < 32; i++)
        menuPage0->f18[i] = menuPage0->mask[i] = 0;
    if (DISPLAY->menuModeFlags & 0x10)
        stage = 59;
    else
        stage = menuMissionStage(DISPLAY->missionSlot);
    {
        short row = menuStageBits[stage].row, col = menuStageBits[stage].bit;
        menuPage0->mask[row] |= 1U << col;
        menuPage0->stage.row = row;
        menuPage0->stage.bit = col;
    }
    menuPage0->f11C = 0;
    menuPage0->frames = SLIDE_FRAMES;
    frame = menuPage0->frames;
    if (menuPage0->selection == 2 || (flags & 0x40))
        setMenuDrawOffset(1, 0, frame * frame);
    if (menuPage0->flags & 1) {
        setMenuDrawOffset(2, -frame * frame, 0);
        playGameSample(0x5A);
    }
    setMenuDrawOffset(3, 0, 0);
    setMenuDrawValue(5, 0);
    clearMenuLabels();
    enableMenuLabel(menuPage0->selection + 185, 1);
    setMenuEntryValue(1, 0);
    if (flags & 0x40) {
        startMenuTrail();
        startMenuPathSprites();
        setMenuClearColor(0, 0, 0);
    } else
        setMenuClearColor(143, 135, 83);
    if ((flags & 0x50) == 0x50)
        saveMenuTextures();
    selectMenuDrawList(2);
    for (j = 1; j < 5; j++)
        setMenuDrawValue(j, 2);
    setMenuDrawValue(menuPage0->selection + 1, 1);
    return 1;
}

int stepMenuPage0(void)
{
    int result;

    menuFrame->packet = drawMenuPanel(menuFrame->packet, menuPage0->selection, 0);
    result = menuPage0Handlers[menuPage0->step]();
    switch (result) {
    case 1:
        menuPage0->step++;
        break;
    case 2:
        return 0x100;
    }
    clearMenuLabels();
    enableMenuLabel(menuPage0->selection + 185, 1);
    func_800D4288();
    menuFrame->packet = func_800D3F40(menuFrame->packet, menuFrame->ot + 14, menuPage0->f14);
    menuFrame->packet = func_800D4414(menuFrame->packet, menuFrame->ot, menuPage0->f14);
    return 0;
}

int (*menuPage0Steps[2])(void) = {initMenuPage0, stepMenuPage0};
