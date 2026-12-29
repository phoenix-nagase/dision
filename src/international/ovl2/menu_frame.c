#include "common.h"
#include "ovl2/variables.h"
#include "ace3/resident.h"

typedef struct {
    short page, step, previous, selection, f8;
    u8 padA[6];
    u_long tables[2][16];
    u_long *ot;
    u8 buffers[2][0x10000];
    int packet;
    u8 pad20098[0x4C];
    int f200E4;
} MenuFrame;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuFrame) == 0x200E8, "International menu allocation");
_Static_assert(__builtin_offsetof(MenuFrame, packet) == 0x20094, "menu packet cursor");
_Static_assert(__builtin_offsetof(GameDisplayState, menuReopenFlags) == 0x964, "page requests");
#endif

extern void stopAllGameVoices(void);
extern MenuFrame *menuFrame;

extern void initMenuDrawState(void);
extern void bindMenuDrawList(void *);
extern void setMenuDrawValue(int, int);
extern void linkMenuDrawTable(u_long *);
extern void func_800D11C0(void);
extern void func_800D1424(void);
extern void func_800D1C30(void);
extern void initMenuEffects(void);
extern int func_800D1554(int, u_long *);
extern void linkMenuEffectOrderingTable(u_long *);
extern int drawMenuEffects(int);
extern int drawMenuList(int);
extern void func_800D1258(void);

typedef int (*MenuStep)(void);

extern MenuStep menuPage0Steps[];
extern MenuStep menuPage1Steps[];
extern MenuStep menuPage2Steps[];
extern MenuStep menuPage3Steps[];
extern MenuStep menuPage5Steps[];
extern MenuStep menuPage6Steps[];
extern MenuStep menuPage7Steps[];
extern MenuStep menuPage9Steps[];
extern MenuStep menuPage10Steps[];
extern MenuStep menuPage11Steps[];
extern MenuStep menuPage12Steps[];
extern MenuStep menuPage13Steps[];
extern MenuStep menuPage14Steps[];
extern MenuStep menuPage15Steps[];

/* Pages 0 and 4 share a step list, as do 7 and 8. */
MenuStep *menuPageSteps[16] = {
    menuPage0Steps, menuPage1Steps, menuPage2Steps, menuPage3Steps,
    menuPage0Steps, menuPage5Steps, menuPage6Steps, menuPage7Steps,
    menuPage7Steps, menuPage9Steps, menuPage10Steps, menuPage11Steps,
    menuPage12Steps, menuPage13Steps, menuPage14Steps, menuPage15Steps
};
u8 menuNextPage[16] = {
    0xFF, 2, 3, 0x7F, 0xFF, 6, 0xFF, 0, 4, 0x7F, 0x80, 12, 0x7F, 0x7F, 0x7F, 10
};
u8 menuPreviousPage[16] = {
    0x7F, 0x7E, 1, 0x7F, 0x7F, 4, 5, 0x7E, 0x7E, 0x7E, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F
};

#define DISPLAY ((GameDisplayState *)gameDisplayState)

void updateMenuMissionFlag(void)
{
    if (DISPLAY->missionSlot >= 32 && DISPLAY->missionSlot < 38)
        DISPLAY->menuModeFlags |= 0x80;
    else
        DISPLAY->menuModeFlags &= ~0x80;
}

int stepMenuPage(void)
{
    int page;

    switch (menuPageSteps[menuFrame->page][menuFrame->step]()) {
    case 1:
        menuFrame->step++;
        break;
    case 0x100:
        page = menuNextPage[menuFrame->page];
        /* The high bit saves a return page. Every forward transition resets the step. */
        if (page & 0x80)
            menuFrame->previous = menuFrame->page;
        menuFrame->step = 0;
        page &= 0x7F;
        if (menuFrame->page == 5)
            updateMenuMissionFlag();
        if (menuFrame->page == 0) {
            switch (menuFrame->selection) {
            case 0:
                if (DISPLAY->menuModeFlags & 0x80)
                    menuFrame->page = 2;
                else
                    menuFrame->page = 1;
                break;
            case 1: menuFrame->page = 7; break;
            case 2: menuFrame->page = 9; break;
            case 3: menuFrame->page = 10; break;
            }
        } else if (menuFrame->page == 4) {
            switch (menuFrame->selection) {
            case 0: menuFrame->page = 5; break;
            case 1: menuFrame->page = 8; break;
            case 2: menuFrame->page = 9; break;
            case 3: menuFrame->page = 10; break;
            }
        } else if (menuFrame->page == 12) {
            updateMenuMissionFlag();
            if (DISPLAY->menuModeFlags & 8)
                menuFrame->page = 9;
            else if (DISPLAY->menuModeFlags & 0x10)
                menuFrame->page = 4;
            else if (DISPLAY->menuModeFlags & 0x80) {
                DISPLAY->menuReopenFlags |= 8;
                return 0x60000002;
            } else
                menuFrame->page = 0;
        } else if (menuFrame->page == 9) {
            if (DISPLAY->menuModeFlags & 8) {
                DISPLAY->menuModeFlags &= ~8;
#ifdef REGION_USA
                if (DISPLAY->difficulty != 1) {
                    DISPLAY->menuReopenFlags |= 4;
                    stopAllGameVoices();
                    return 0x60000004;
                }
#endif
            }
            if (DISPLAY->menuModeFlags & 0x10)
                menuFrame->page = 4;
            else
                menuFrame->page = 0;
        } else if (menuFrame->page == 13 || menuFrame->page == 14) {
            if (DISPLAY->menuModeFlags & 0x10)
                menuFrame->page = 4;
            else
                menuFrame->page = 0;
        } else if (menuFrame->page == 6) {
            if (DISPLAY->menuModeFlags & 0x80)
                menuFrame->page = 2;
            else
                menuFrame->page = 1;
        } else if (page != 0x7F)
            menuFrame->page = page;
        break;
    case 0x200:
        menuFrame->step = 0;
        if (menuPreviousPage[menuFrame->page] == 1) {
            if (DISPLAY->menuModeFlags & 0x80)
                menuFrame->page = menuFrame->previous;
            else
                menuFrame->page = 1;
        } else if (menuPreviousPage[menuFrame->page] == 0x7E)
            menuFrame->page = menuFrame->previous;
        else if (menuPreviousPage[menuFrame->page] != 0x7F)
            menuFrame->page = menuPreviousPage[menuFrame->page];
        break;
    case 0x80:
        DISPLAY->menuReopenFlags |= 8;
        return 0x60000002;
    case 0x20:
        DISPLAY->menuReopenFlags |= 4;
        stopAllGameVoices();
        return 0x60000004;
    case 0x10:
        DISPLAY->menuReopenFlags |= 0x20;
        DISPLAY->f3A0 = 3;
        stopAllGameVoices();
        return 0x60000009;
    }
    return 0;
}

int initInternationalMenu(void)
{
    displayControl->displayMode = 1;
    displayControl->vsyncMode = 0;
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 9;
    menuFrame = allocResidentBytes(sizeof(MenuFrame));
    menuFrame->page = 0;
    menuFrame->previous = 0;
    menuFrame->step = 0;
    menuFrame->selection = 0;
    menuFrame->f8 = 0;
    menuFrame->f200E4 = 0;
    DISPLAY->menuModeFlags |= 0x42;
    if (DISPLAY->menuModeFlags & 8) {
        DISPLAY->menuModeFlags &= ~2;
        DISPLAY->menuModeFlags |= 0x10;
    }
    if (DISPLAY->menuModeFlags & 0x10)
        DISPLAY->menuModeFlags &= ~2;
    if (DISPLAY->f957) {
        menuFrame->page = 13;
        DISPLAY->f957 = 0;
    } else if (DISPLAY->menuReopenFlags & 0x10) {
        menuFrame->page = 14;
        DISPLAY->menuReopenFlags &= ~0x10;
    } else if (DISPLAY->menuReopenFlags & 0x20) {
        menuFrame->page = 15;
        DISPLAY->menuReopenFlags &= ~0x20;
        menuFrame->selection = 3;
        if (DISPLAY->menuModeFlags & 0x10)
            menuFrame->previous = 4;
        DISPLAY->missionSlot = DISPLAY->savedMissionSlot;
        DISPLAY->stageEntryId = DISPLAY->savedStageEntryId;
    } else if (DISPLAY->menuReopenFlags & 8) {
        DISPLAY->menuReopenFlags &= ~8;
        menuFrame->page = 11;
    }
    updateMenuMissionFlag();
    initMenuDrawState();
    bindMenuDrawList(0);
    func_800D11C0();
    func_800D1424();
    func_800D1C30();
    initMenuEffects();
    return 0x4000000;
}

void menuFrameNoop(void)
{
}

void linkMenuFrame(void)
{
    menuFrame->ot = menuFrame->tables[DISPLAY->displayBufferIndex];
    menuFrame->packet = (int)menuFrame->buffers[DISPLAY->displayBufferIndex];
    ClearOTagR(menuFrame->ot, 16);
    setaddr(menuFrame->ot, getaddr(DISPLAY->f8));
    setaddr(DISPLAY->f8, &menuFrame->ot[15]);
    linkMenuDrawTable(menuFrame->ot + 13);
}

int runMenuFrame(void)
{
    int result;

    linkMenuFrame();
    if (DISPLAY->input.deviceKind & 0x10)
        setMenuDrawValue(120, 1);
    else
        setMenuDrawValue(120, 0);
    result = stepMenuPage();
    if (result)
        return result;

    menuFrame->packet = func_800D1554(menuFrame->packet, menuFrame->ot);
    linkMenuEffectOrderingTable(menuFrame->ot + 15);
    menuFrame->packet = drawMenuEffects(menuFrame->packet);
    menuFrame->packet = drawMenuList(menuFrame->packet);
    func_800D1258();
    return 0;
}

int advanceMenuStep(void)
{
    return 1;
}

int readMenuPageButton(void)
{
    if (DISPLAY->input.pressed & 0x10)
    return 0x100;
    if (DISPLAY->input.pressed & 0x20)
    return 0x200;
    return 0;
}
