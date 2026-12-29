#include "common.h"
#include "psyq/libapi.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/international_card.h"

#define DISPLAY ((GameDisplayState *)gameDisplayState)

/* Each checksum skips the leading checksum word. Keep the byte count
 * signed and local to reproduce the PSX compiler's division sequence. */
static inline int menuSaveChecksum(int *p, int bytes)
{
    int sum = 0x41434533;
    int i;

    p++;
    for (i = 1; i < bytes / 4; i++)
        sum ^= *p++;
    return sum;
}

void backupMenuSaveAccount(void)
{
    int bytes = sizeof(MenuSaveAccount);

    menuSaveState->account.checksum = menuSaveChecksum((int *)&menuSaveState->account, bytes);
    menuSaveState->backupAccount = menuSaveState->account;
}

void backupMenuSaveSlots(void)
{
    int bytes;
    int *p;
    int i;

    for (i = 0; i < 6; i++) {
        bytes = sizeof(MenuSaveSlot);
        p = (int *)&menuSaveState->slots[i];
        menuSaveState->slots[i].checksum = menuSaveChecksum(p, bytes);
        if (i == menuSaveState->account.selectedSaveSlot)
            menuSaveState->backupSlot = menuSaveState->slots[i];
    }
}

int stepMenuCardWrite(int port, int restart)
{
    int result;

    if (!stopMenuCardPollingAndCheckIdle())
        return 0;
    if (!(menuSaveState->portState[port] & 1)) {
        menuSaveState->account.saveId = MENU_RECORDS->saveId = DISPLAY->vsyncTick;
        backupMenuSaveAccount();
        backupMenuSaveSlots();
        menuSaveState->fileDescriptor = open(menuSaveState->saveFilePaths[port], 0x8002);
        if (menuSaveState->fileDescriptor == -1) {
            if (menuSaveState->transferRetries < 3) {
                menuSaveState->transferRetries++;
                return 0;
            }
            resetMenuCardPorts();
            menuSaveState->portState[port] &= ~1;
            return -1;
        }
        write(menuSaveState->fileDescriptor, menuSaveState, MENU_POLL_OFFSET - 0x20);
        menuSaveState->portState[port] |= 1;
    }
    result = pollMenuCardEvent(port, 0);
    if (result == -1)
        return 0;
    close(menuSaveState->fileDescriptor);
    menuSaveState->portState[port] &= ~1;
    if (result != 0) {
        if (menuSaveState->transferRetries < 3) {
            menuSaveState->transferRetries++;
            return 0;
        }
        menuSaveState->portState[port] &= ~1;
        resetMenuCardPorts();
        return -1;
    }
    if (restart == 1)
        resetMenuCardPorts();
    return 1;
}

static inline int menuSaveValid(int *p, int bytes)
{
    int saved = *p++;
    int sum = 0x41434533;
    int i;

    for (i = 1; i < bytes / 4; i++)
        sum ^= *p++;
    return sum == saved;
}

int recoverMenuSaveAccount(void)
{
    int bytes = sizeof(MenuSaveAccount);

    if (menuSaveValid((int *)&menuSaveState->account, bytes))
        return 1;
    if (menuSaveValid((int *)&menuSaveState->backupAccount, bytes)) {
        menuSaveState->account = menuSaveState->backupAccount;
        return 2;
    }
    return 0;
}

/* Only the selected slot has a backup. Other damaged slots lose their flags. */
void recoverMenuSaveSlots(void)
{
    int i, j, *p, bytes, sum, saved;

    for (i = 0; i < 6; i++) {
        p = (int *)&menuSaveState->slots[i];
        bytes = sizeof(MenuSaveSlot);
        sum = 0x41434533;
        saved = *p++;
        for (j = 1; j < bytes / 4; j++)
            sum ^= *p++;
        if (sum != saved) {
            if (i == menuSaveState->account.selectedSaveSlot) {
                p = (int *)&menuSaveState->backupSlot;
                bytes = sizeof(MenuSaveSlot);
                sum = 0x41434533;
                saved = *p++;
                for (j = 1; j < bytes / 4; j++)
                    sum ^= *p++;
                if (sum == saved)
                    menuSaveState->slots[i] = menuSaveState->backupSlot;
                else
                    menuSaveState->slots[i].flags = 0;
            } else
                menuSaveState->slots[i].flags = 0;
        }
    }
}

int stepMenuCardRead(int port, int restart)
{
    int result;

    if (!stopMenuCardPollingAndCheckIdle())
        return 0;
    if (!(menuSaveState->portState[port] & 1)) {
        menuSaveState->fileDescriptor = open(menuSaveState->saveFilePaths[port], 0x8001);
        if (menuSaveState->fileDescriptor == -1) {
            if (menuSaveState->transferRetries < 3) {
                menuSaveState->transferRetries++;
                return 0;
            }
            resetMenuCardPorts();
            menuSaveState->portState[port] &= ~1;
            return -1;
        }
        read(menuSaveState->fileDescriptor, menuSaveState, MENU_POLL_OFFSET - 0x20);
        menuSaveState->portState[port] |= 1;
    }
    result = pollMenuCardEvent(port, 0);
    if (result == -1)
        return 0;
    close(menuSaveState->fileDescriptor);
    menuSaveState->portState[port] &= ~1;
    if (!recoverMenuSaveAccount())
        return 2;
    recoverMenuSaveSlots();
    /* Europe leaves polling stopped when a different save is detected. */
    if (menuSaveState->account.saveId != MENU_RECORDS->saveId) {
#ifdef REGION_USA
        resetMenuCardPorts();
#endif
        return 3;
    }
    if (result != 0) {
        if (menuSaveState->transferRetries < 3) {
            menuSaveState->transferRetries++;
            return 0;
        }
        menuSaveState->portState[port] &= ~1;
        resetMenuCardPorts();
        return -1;
    }
    menuSaveState->portState[port] &= ~1;
    if (restart == 1)
        resetMenuCardPorts();
    return 1;
}

MenuSaveSlot *getOccupiedMenuSlot(int i)
{
    MenuSaveSlot *slot = &menuSaveState->slots[i];

    /* Callers supply a nonnegative index. Retail checks only the upper bound. */
    if (i < 6) {
        if (slot->flags & 1)
            return slot;
        return 0;
    }
    return 0;
}

#ifdef REGION_USA
int getMenuSaveFlags(void)
{
    return menuSaveState->account.flags;
}
#endif

u8 betterMenuRank(u8 *ranks, u8 *packed, int i)
{
    u8 rank = ranks[i] & 15;
    u8 other;

    if (!(i & 1))
        other = packed[i / 2] & 15;
    else
        other = packed[i / 2] >> 4;
    if (!rank || (other && other < rank))
        rank = other;
    return rank;
}

void mergeMenuSaveRecords(void)
{
    MenuSaveAccount *m = &menuSaveState->account;
    MenuRecords *r = MENU_RECORDS;
    int i, j;

    r->flags |= m->flags;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            if ((m->stageOptionBits[i] >> j) & 1)
                r->stageOptionFlags[i * 8 + j] = 1;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if ((m->stageEntryBits[i] >> j) & 1)
                r->stageEntryFlags[i * 8 + j] = 1;
        }
    }
    /* The merge uses three of the four stored rows. */
    for (i = 0; i < 60; i++) {
        if (r->bestFrames[0][i] > m->bestFrames[0][i])
            r->bestFrames[0][i] = m->bestFrames[0][i];
        if (r->bestFrames[1][i] > m->bestFrames[1][i])
            r->bestFrames[1][i] = m->bestFrames[1][i];
        if (r->bestFrames[2][i] > m->bestFrames[2][i])
            r->bestFrames[2][i] = m->bestFrames[2][i];
    }
    for (i = 0; i < 60; i++) {
        r->bestRank[0][i] = betterMenuRank(r->bestRank[0], m->packedRanks[0], i);
        r->bestRank[1][i] = betterMenuRank(r->bestRank[1], m->packedRanks[1], i);
        r->bestRank[2][i] = betterMenuRank(r->bestRank[2], m->packedRanks[2], i);
    }
    if (r->savedMissionFrames < m->savedMissionFrames)
        r->savedMissionFrames = m->savedMissionFrames;
    if (r->totalDebriefEvents < m->totalDebriefEvents)
        r->totalDebriefEvents = m->totalDebriefEvents;
    if (r->menuCrashTotal > m->menuCrashTotal)
        r->menuCrashTotal = m->menuCrashTotal;
}
