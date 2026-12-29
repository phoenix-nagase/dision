#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "ovl2/international_equipment.h"
#include "ovl2/international_pages.h"

extern MenuPage12 *menuPage12;
extern MenuAircraft menuAircraftTable[21];
extern MenuLoadout menuLoadouts[21];
extern int menuMissionIndexAt(int);
extern void setMenuDrawOffset(int, int, int);
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern void uploadMenuTim(s32 **, int, int, RECT *, int);

#define PAGE menuPage12
#define DISPLAY ((GameDisplayState *)gameDisplayState)

void collectMenuMissionAircraft(int mission)
{
    int i;

    if (!(PAGE->mode & 1)) {
        for (i = 0; i < 21; i++) {
            if (menuAircraftTable[i].mission == mission) {
                PAGE->aircraft[PAGE->count] = i;
                PAGE->count++;
            }
        }
    }
}

void collectMenuGroupAircraft(int mission)
{
    MenuRecords *records = MENU_RECORDS;
    int seen[37];
    int score = 0, slot = 0;
    int i, group, rank, owned, other;

    for (i = 0; i < 37; i++)
        seen[i] = 0;
    for (i = 0; i < 40; i++) {
        if (menuMissions.data.rows[i].index == mission) {
            slot = i;
            break;
        }
    }
    group = menuMissions.data.rows[slot].group;
    for (i = 0; i < 40; i++) {
        if (menuMissions.data.rows[i].group != group || seen[menuMissions.data.rows[i].index] == 1)
            continue;
        seen[menuMissions.data.rows[i].index] = 1;
        if (PAGE->mode & 1) {
            rank = records->bestRank[0][menuMissions.data.rows[i].index];
            other = records->bestRank[1][menuMissions.data.rows[i].index];
            if (other && other < rank)
                rank = other;
            other = records->bestRank[2][menuMissions.data.rows[i].index];
            if (other && other < rank)
                rank = other;
        } else {
            rank = records->lastRank[menuMissions.data.rows[i].index];
        }
        if (rank == 1)
            score += 3;
        else if (rank == 2)
            score += 2;
        else if (rank == 3)
            score++;
    }
    for (i = 0; i < 21; i++) {
        MenuAircraft *plane = &menuAircraftTable[i];

        if (plane->group != group || score < plane->points)
            continue;
        if (PAGE->mode & 1)
            owned = records->stageEntryFlags[plane->id];
        else
            owned = records->slotEntryFlags[plane->id];
        if (owned != 1) {
            PAGE->aircraft[PAGE->count] = i;
            PAGE->count++;
        }
    }
}

void collectMenuFinalAircraft(int mission)
{
    MenuRecords *records = MENU_RECORDS;
    int i;

    if (mission != 36)
        return;
    if (records->bestRank[0][mission] == 1 || records->bestRank[1][mission] == 1 ||
        records->bestRank[2][mission] == 1) {
        if (records->stageEntryFlags[19] == 1)
            return;
        records->stageEntryFlags[19] = 1;
        for (i = 0; i < 21; i++) {
            if (menuAircraftTable[i].id == 19) {
                PAGE->aircraft[PAGE->count] = i;
                PAGE->count++;
                break;
            }
        }
    }
}

void collectMenuAircraft21(void)
{
    MenuRecords *records = MENU_RECORDS;
    int i, missing = 0;

    if (records->stageEntryFlags[21] == 1)
        return;
    for (i = 1; i < 37; i++) {
        if (records->bestRank[0][i] == 1 || records->bestRank[1][i] == 1 || records->bestRank[2][i] == 1)
            continue;
        missing = 1;
        break;
    }
    if (missing)
        return;
    records->stageEntryFlags[21] = 1;
    for (i = 0; i < 21; i++) {
        if (menuAircraftTable[i].id == 21) {
            if (DISPLAY->menuModeFlags & 24) {
                PAGE->aircraft[PAGE->count] = i;
                PAGE->count++;
            }
            break;
        }
    }
}

void collectMenuAircraft20(void)
{
    MenuRecords *records = MENU_RECORDS;
    int i, missing = 0;

    if (records->stageEntryFlags[20] == 1)
        return;
    for (i = 1; i < 37; i++) {
        if (records->bestRank[1][i] == 1 || records->bestRank[2][i] == 1)
            continue;
        missing = 1;
        break;
    }
    if (missing)
        return;
    records->stageEntryFlags[20] = 1;
    for (i = 0; i < 21; i++) {
        if (menuAircraftTable[i].id == 20) {
            if (DISPLAY->menuModeFlags & 24) {
                PAGE->aircraft[PAGE->count] = i;
                PAGE->count++;
            }
            break;
        }
    }
}

void applyMenuAircraftUnlocks(void)
{
    MenuRecords *records = MENU_RECORDS;
    int i;

    for (i = 0; i < PAGE->count; i++) {
        MenuAircraft *plane = &menuAircraftTable[PAGE->aircraft[i]];
        records->stageEntryFlags[plane->id] = 1;
        if (!(PAGE->mode & 1) && plane->accountOnly != 1)
            records->slotEntryFlags[plane->id] = 1;
    }
}

void collectMenuAircraftUnlocks(int mission, int previous)
{
    collectMenuMissionAircraft(mission);
    collectMenuGroupAircraft(previous);
    collectMenuFinalAircraft(previous);
    collectMenuAircraft21();
    collectMenuAircraft20();
    if (DISPLAY->menuModeFlags & 8) {
#ifdef REGION_USA
        MenuRecords *records = MENU_RECORDS;
        if (DISPLAY->difficulty == 0)
            records->flags |= 2;
        else if (DISPLAY->difficulty == 1)
            records->flags |= 1;
        else if (DISPLAY->difficulty == 2)
            records->flags |= 4;
#else
        MENU_RECORDS->flags |= 3;
#endif
        MENU_RECORDS->stageOptionFlags[12] = 1;
    }
    applyMenuAircraftUnlocks();
}

void unlockMenuLoadout(int id)
{
    MenuLoadout *row = menuLoadouts;
    MenuRecords *records = MENU_RECORDS;
    int i;

    for (i = 0; i < 21; i++) {
        if (menuLoadouts[i].id == id) {
            row = &menuLoadouts[i];
            break;
        }
    }
    for (i = 0; i < row->guns; i++)
        records->stageOptionFlags[row->gunIds[i]] = 1;
    for (i = 0; i < row->missiles; i++)
        records->stageOptionFlags[row->missileIds[i] + 6] = 1;
}

void unlockMenuAircraftWeapons(void)
{
    int i;

    for (i = 0; i < PAGE->count; i++)
        unlockMenuLoadout(menuAircraftTable[PAGE->aircraft[i]].id);
}

void unlockMenuRankWeapon(void)
{
    MenuRecords *records = MENU_RECORDS;
    int missing = 0, i;

    for (i = 1; i < 37; i++) {
        if (records->bestRank[2][i] != 1) {
            missing = 1;
            break;
        }
    }
    if (!missing)
        records->stageOptionFlags[11] = 1;
}

void unlockMenuMissionOption(int mission)
{
    MenuRecords *records = MENU_RECORDS;

    if (mission == 18)
        records->stageOptionFlags[13] = 1;
}

void applyMenuOptionUnlocks(int mission)
{
    unlockMenuAircraftWeapons();
    unlockMenuRankWeapon();
    unlockMenuMissionOption(mission);
}

void requestMenuRewardImage(void)
{
    if (!(PAGE->mode & 2)) {
        if (PAGE->mode & 4) {
            PAGE->mode &= ~4;
            PAGE->mode |= 2;
        } else {
            PAGE->mode |= 2;
            PAGE->slide = 0;
        }
    }
}

void stepMenuRewardImage(void)
{
    int frame = PAGE->slide;
    u8 *aircraft = PAGE->aircraft;

    /* Both PSX releases leave the third argument (a2) unspecified. */
    ((void (*)(int, int))setMenuDrawOffset)(1, -frame * frame);
    if (PAGE->mode & 2) {
        if (frame < 25)
            PAGE->slide++;
        else {
            PAGE->mode &= ~2;
            PAGE->mode |= 4;
            uploadMenuTim(menuFrame->f200AC, aircraft[PAGE->index], 14368, &PAGE->area, 1);
            uploadMenuTim(menuFrame->f200B0, aircraft[PAGE->index], 2088, 0, 1);
            PAGE->name = menuAircraftTable[aircraft[PAGE->index]].name;
            PAGE->detail = menuAircraftTable[aircraft[PAGE->index]].detail;
        }
    } else if (PAGE->mode & 4) {
        if (frame > 0)
            PAGE->slide--;
        else
            PAGE->mode &= ~4;
    }
}

int openMenuRewards(void)
{
    int mission = menuMissionIndexAt(DISPLAY->missionSlot);
    int previous = menuMissionIndexAt(menuFrame->savedMissionSlot);

    collectMenuAircraftUnlocks(mission, previous);
    applyMenuOptionUnlocks(mission);
    if (!PAGE->count)
        return 2;
    else {
        PAGE->area.x = 960;
        PAGE->area.y = 256;
        PAGE->area.w = 32;
        PAGE->area.h = 144;
        uploadMenuTim(menuFrame->f200AC, PAGE->aircraft[0], 14368, &PAGE->area, 1);
        uploadMenuTim(menuFrame->f200B0, PAGE->aircraft[0], 2088, 0, 1);
        selectMenuDrawList(6);
        PAGE->name = menuAircraftTable[PAGE->aircraft[0]].name;
        PAGE->detail = menuAircraftTable[PAGE->aircraft[0]].detail;
        return 1;
    }
}

int revealMenuReward(void)
{
    setMenuEntryValue(2, PAGE->reveal);
    if (PAGE->reveal < 10) {
        PAGE->reveal++;
        return 0;
    } else {
        clearMenuLabels();
        enableMenuLabel(206, 1);
        enableMenuLabel(205, 1);
        return 1;
    }
}

int browseMenuRewards(void)
{
#ifdef REGION_USA
    int skip = 0;

    if (DISPLAY->input.deviceKind & 0x10) {
        if (DISPLAY->padInput[0].axes[3] > 128 || DISPLAY->padInput[0].axes[0] > 128 ||
            DISPLAY->padInput[0].axes[2] > 128 || (DISPLAY->padInput[0].pressed & 0x9C08))
            skip = 1;
    } else if (DISPLAY->padInput[0].pressed & 0xFF08)
        skip = 1;
    if (skip) {
        if (PAGE->index < PAGE->count - 1) {
            requestMenuRewardImage();
            PAGE->index++;
        } else {
            return 2;
        }
    }
#else
    if (DISPLAY->input.pressed & 0x30)
        return 2;
    if (DISPLAY->input.pressed & 8) {
        if (PAGE->index < PAGE->count - 1) {
            requestMenuRewardImage();
            PAGE->index++;
        }
    } else if (DISPLAY->input.pressed & 4) {
        if (PAGE->index > 0) {
            requestMenuRewardImage();
            PAGE->index--;
        }
    }
#endif
    stepMenuRewardImage();
    menuFrame->packet = drawMenuText(20, PAGE->name, menuFrame->ot, menuFrame->packet, 150, 300, 0x808080);
    menuFrame->packet = drawMenuText(20, PAGE->detail, menuFrame->ot, menuFrame->packet, 150, 320, 0x808080);
    return 0;
}

extern MenuPage12 menuRewardState;
MenuPage12 *menuPage12 = &menuRewardState;
int (*menuPage12Handlers[])(void) = {openMenuRewards, revealMenuReward, browseMenuRewards};
