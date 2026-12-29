#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "ovl2/international_pages.h"

extern MenuPage5 *menuPage5;
extern int playGameSample(int);
extern int menuMissionSlot(int);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern void uploadMenuTim(s32 **, int, int, RECT *, int);
extern void setMenuDrawValue(int, int);

#define PAGE menuPage5
#ifdef REGION_USA
#define MISSION_FLASH_TICKS 30
#else
#define MISSION_FLASH_TICKS 25
#endif
#define DISPLAY ((GameDisplayState *)gameDisplayState)

int drawMenuMissionList(int packet, u_long *ot, u8 *missions, int count, int index)
{
    int first = index - index % 4;
    int y = 0;
    int i;

    for (i = first; i < first + 4; i++) {
        int slot;

        if (i >= count)
            continue;
        if (i % 4 == 0)
            y = 214;
        else if (i % 4 == 1)
            y = 257;
        else if (i % 4 == 2)
            y = 300;
        else if (i % 4 == 3)
            y = 343;
        slot = menuMissionSlot(missions[i]);
        packet = drawMenuText(8, menuMissions.data.rows[slot].name, ot, packet, 56, y, 0x808080);
    }
    return packet;
}

int resetMenuMissionList(void)
{
    int i;

    for (i = 0; i < 36; i++)
        PAGE->missions[i] = 0;
    PAGE->count = 0;
    PAGE->index = 0;
    return 1;
}

/* FAKE(block): GCC 2.8.1 weights the page and list references differently
 * when these single-pass blocks are flattened. Keep the selection update
 * inside the append so the six saved registers match both releases. */
#define FINISH_MISSION_ROW(display, slot) do { \
    if (((GameDisplayState *)*(display))->missionSlot == (u8)(slot)) \
        PAGE->index = PAGE->count; \
    PAGE->count++; \
} while (0)

#define APPEND_MISSION_ROW(list, mission, slot) do { \
    int row = PAGE->count; \
    char **display = &gameDisplayState; \
    (list)[row] = (mission); \
    FINISH_MISSION_ROW(display, slot); \
} while (0)

int buildMenuMissionList(void)
{
    MenuRecords *records = MENU_RECORDS;
    u8 *missions = PAGE->missions;
    int i;

    for (i = 0; i < 36; i++) {
        int mission = i + 1;
        u8 slot = menuMissionSlot(mission);

        /* FAKE(block): keep the rank check inside the single-pass scan. */
        do {
            if (!(records->bestRank[0][(u8)mission] ||
                  records->bestRank[1][(u8)mission] ||
                  records->bestRank[2][(u8)mission]))
                break;
            APPEND_MISSION_ROW(missions, mission, slot);
        } while (0);
    }
    return 2;
}

#undef APPEND_MISSION_ROW
#undef FINISH_MISSION_ROW

int showMenuMissionList(void)
{
    int i;

    uploadMenuTim(menuFrame->f200A4, PAGE->missions[PAGE->index] - 1, 0x1480, 0, 0);
    menuFrame->packet = drawMenuMissionList(menuFrame->packet, menuFrame->ot, PAGE->missions,
                                           PAGE->count, PAGE->index);
    selectMenuDrawList(10);
    for (i = 0; i < 4; i++) {
        if (PAGE->index % 4 == i)
            setMenuDrawValue(i + 7, 1);
        else if ((PAGE->index / 4) * 4 + i < PAGE->count)
            setMenuDrawValue(i + 7, 2);
        else
            setMenuDrawValue(i + 7, 0);
    }
    return 1;
}

int chooseMenuMission(void)
{
    int pressed = DISPLAY->input.pressed;
    int repeat = DISPLAY->input.pressedOrRepeat;
    int i;

    menuFrame->packet = drawMenuMissionList(menuFrame->packet, menuFrame->ot, PAGE->missions,
                                           PAGE->count, PAGE->index);
    if (pressed & 16) {
        PAGE->flags |= 1;
        playGameSample(60);
        return 2;
    }
    if (pressed & 32) {
        playGameSample(59);
        return 2;
    }
    if (repeat & 2) {
        if (PAGE->index < PAGE->count - 1) {
            playGameSample(61);
            PAGE->index++;
            uploadMenuTim(menuFrame->f200A4, PAGE->missions[PAGE->index] - 1, 0x1480, 0, 0);
            PAGE->flash = MISSION_FLASH_TICKS;
            PAGE->flags &= ~6;
            PAGE->flags |= 4;
        }
    } else if (DISPLAY->input.pressedOrRepeat & 1) {
        if (PAGE->index > 0) {
            playGameSample(61);
            PAGE->index--;
            uploadMenuTim(menuFrame->f200A4, PAGE->missions[PAGE->index] - 1, 0x1480, 0, 0);
            PAGE->flash = MISSION_FLASH_TICKS;
            PAGE->flags &= ~6;
            PAGE->flags |= 2;
        }
    } else if (pressed & 512) {
        if (PAGE->index < PAGE->count - 1)
            playGameSample(61);
        PAGE->index += 4;
        if (PAGE->index >= PAGE->count)
            PAGE->index = PAGE->count - 1;
        uploadMenuTim(menuFrame->f200A4, PAGE->missions[PAGE->index] - 1, 0x1480, 0, 0);
        PAGE->flash = MISSION_FLASH_TICKS;
        PAGE->flags &= ~6;
        PAGE->flags |= 4;
    } else if (pressed & 256) {
        if (PAGE->index)
            playGameSample(61);
        PAGE->index -= 4;
        if (PAGE->index < 0)
            PAGE->index = 0;
        uploadMenuTim(menuFrame->f200A4, PAGE->missions[PAGE->index] - 1, 0x1480, 0, 0);
        PAGE->flash = MISSION_FLASH_TICKS;
        PAGE->flags &= ~6;
        PAGE->flags |= 2;
    }
    for (i = 0; i < 4; i++) {
        if (PAGE->index % 4 == i)
            setMenuDrawValue(i + 7, 1);
        else if ((PAGE->index / 4) * 4 + i < PAGE->count)
            setMenuDrawValue(i + 7, 2);
        else
            setMenuDrawValue(i + 7, 0);
    }
    if (PAGE->flash > 0) {
        if (PAGE->flags & 2) {
            setMenuDrawValue(5, 1);
            setMenuDrawValue(6, 2);
        } else if (PAGE->flags & 4) {
            setMenuDrawValue(5, 2);
            setMenuDrawValue(6, 1);
        }
        PAGE->flash--;
    } else {
        PAGE->flags &= ~6;
        if (PAGE->index == 0)
            setMenuDrawValue(5, 0);
        else
            setMenuDrawValue(5, 2);
        if (PAGE->index == PAGE->count - 1)
            setMenuDrawValue(6, 0);
        else
            setMenuDrawValue(6, 2);
    }
    return 0;
}

int acceptMenuMission(void)
{
    if (PAGE->flags & 1) {
        DISPLAY->missionSlot = menuMissionSlot(PAGE->missions[PAGE->index]);
        return 4;
    }
    return 4;
}

extern MenuPage5 menuMissionListState;
MenuPage5 *menuPage5 = &menuMissionListState;
typedef int (*MenuPageStep)(void);
MenuPageStep menuMissionListInit[] = {resetMenuMissionList, buildMenuMissionList};
MenuPageStep menuMissionListBrowse[] = {showMenuMissionList, chooseMenuMission};
MenuPageStep menuMissionListFinish[] = {acceptMenuMission};
MenuPageStep *menuPage5Handlers[] = {
    menuMissionListInit, menuMissionListBrowse, menuMissionListFinish,
};
