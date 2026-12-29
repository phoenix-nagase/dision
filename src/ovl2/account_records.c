#include "common.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"
#include "psyq/string.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/panel.h"

/* Per-slot blocks copied between the context (0x5C each at 0x15C) and the save record (0x44 each at 0x2C4). */
typedef struct { short b[12]; } Ovl2SlotTail;
typedef struct { short buttons[20]; Ovl2SlotTail options; int flags; } Ovl2RecSlot;
/* The context seen from a slot's start: its halfword table at 0x15C, the tail block at 0x19C and a word at 0x1B4. */
typedef struct { char pad0[0x15C]; short buttons[32]; Ovl2SlotTail options; int flags; } Ovl2CxSlotAt;
/* The 0x480-byte save record behind MenuCardState.workingAccount, as packAccountRecord fills it. */
typedef struct {
    char pad0[4];
    int saveId;
    char pad8[0xC];
    short selectedSaveSlot;
    u16 f16;
    u8 stageOptionBits[2];
    u8 stageEntryBits[8];
    short bestFrames0[0x3C];
    short bestFrames1[0x3C];
    short bestFrames2[0x3C];
    short bestFrames3[0x3C];
    u8 packedBestRank0[0x1E];
    u8 packedBestRank1[0x1E];
    u8 packedBestRank2[0x1E];
    u8 packedBestRank3[0x1E];
    u8 packedDetailStatus[0x14];
    u8 packedPictureStatus[0x2D];
    char pad2BB[5];
    short totalDebriefEvents;
    short totalCrashes;
    Ovl2RecSlot packedPadProfiles[6];
    u8 audioFlags;
    u8 voiceVolume;
    u8 cdVolume;
    char pad45F;
    short screenX;
    short screenY;
    u8 f464;
    char pad465[3];
    int optionBits;
    u8 f46C[0x11];
} Ovl2McFull;

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText59);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText58);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText57);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText56);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText55);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText54);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText53);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText52);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText51);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText50);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText48);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText47);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText46);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText45);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText44);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText43);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText42);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText41);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText40);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText39);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText38);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText37);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText36);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText35);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText34);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText33);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText32);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText31);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText30);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText29);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText28);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText27);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText26);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText25);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText24);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText23);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText22);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText21);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText20);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText19);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText18);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText17);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText16);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText15);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText14);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText13);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText12);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText11);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText10);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText09);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText08);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText07);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText06);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText05);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText04);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveMissionText00);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveFactionText05);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveFactionText04);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveFactionText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveFactionText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveFactionText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveFactionText00);

int resetMenuCardPorts(void)
{
    OVL2_DF0->pollingEnabled = 1;
    OVL2_DF0->pollStep[0] = 1;
    OVL2_DF0->statusReady[0] = 0;
    OVL2_DF0->fileOpenSucceeded[0] = 0;
    OVL2_DF0->loadResult[0] = 0;
    OVL2_DF0->pollRetryCount[0] = 0;
    OVL2_DF0->pollStep[1] = 1;
    OVL2_DF0->statusReady[1] = 0;
    OVL2_DF0->fileOpenSucceeded[1] = 0;
    OVL2_DF0->loadResult[1] = 0;
    OVL2_DF0->pollRetryCount[1] = 0;
    OVL2_DF0->pollingPort = 0;
    return 1;
}

int stopMenuCardPollingAndCheckIdle(void)
{
    MenuCardState *p = OVL2_DF0;

    p->pollingEnabled = 0;
    if (p->pollStep[0])
        return 0;
    return p->pollStep[1] == 0;
}

int getMenuCardPortStatus(s32 i)
{
    if (menuCardState->statusReady[i] == 0) {
        if (menuCardState->infoOrClearResult[i] != 2) {
            return 0;
        }
        return 6;
    }
    switch (menuCardState->infoOrClearResult[i]) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 0:
    case 3:
        switch (menuCardState->loadResult[i]) {
        case 0:
            if (menuCardState->fileOpenSucceeded[i] == 1) {
                return 5;
            }
            if (menuCardState->fileOpenSucceeded[i] == 0) {
                return 4;
            }
            /* fallthrough */
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        }
        break;
    }
    return -1;
}

int pollMenuCardEvent(int index, int value)
{
    if (TestEvent(OVL2_DF0->events[0]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 0;
    }
    if (TestEvent(OVL2_DF0->events[1]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 1;
    }
    if (TestEvent(OVL2_DF0->events[2]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 2;
    }
    if (TestEvent(OVL2_DF0->events[3]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 3;
    }
    return -1;
}

void drainMenuCardEvents(void)
{
    TestEvent(OVL2_DF0->events[0]);
    TestEvent(OVL2_DF0->events[1]);
    TestEvent(OVL2_DF0->events[2]);
    TestEvent(OVL2_DF0->events[3]);
}

void drainMenuCardClearEvents(void)
{
    TestEvent(OVL2_DF0->events[4]);
    TestEvent(OVL2_DF0->events[5]);
    TestEvent(OVL2_DF0->events[6]);
    TestEvent(OVL2_DF0->events[7]);
}

int pollMenuCardClearEvent(int index, int value)
{
    if (TestEvent(OVL2_DF0->events[4]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 0;
    }
    if (TestEvent(OVL2_DF0->events[5]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 1;
    }
    if (TestEvent(OVL2_DF0->events[6]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 2;
    }
    if (TestEvent(OVL2_DF0->events[7]) == 1) {
        OVL2_DF0->pollStep[index] = value;
        return 3;
    }
    return -1;
}

int getMenuVSyncTick(void) {
    return OVL2_CX->vsyncTick;
}

void copyMenuWorkingAccountNameToPlayer(void)
{
    strcpy(((GameDisplayState *)gameDisplayState)->playerName, (char *)OVL2_DF0->workingAccount + 8);
}

void copyPlayerNameToMenuWorkingAccount(void)
{
    strcpy((char *)OVL2_DF0->workingAccount + 8, ((GameDisplayState *)gameDisplayState)->playerName);
}

void packAccountRecord(void)
{
    Ovl2McFull *m;
    MenuRecordBlock *r;
    Ovl2RecSlot *d;
    int i;
    int j;
    int o;
    u8 *p;

    m = (Ovl2McFull *)OVL2_DF0->workingAccount;
    r = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    m->saveId = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.saveId;
    for (j = 0; j < 6; j++) {
        d = &m->packedPadProfiles[j];
        for (i = 0xB; i < 0x1F; i++) {
            d->buttons[i - 0xB] = *(short *)(gameDisplayState + (j * 0x5C + i * 2) + 0x15C);
        }
        o = j * 0x5C;
        d->options = *(Ovl2SlotTail *)(gameDisplayState + o + 0x19C);
        d->flags = ((GameDisplayState *)gameDisplayState)->profiles[j].flags;
        if (((int *)gameDisplayState)[0x48] & 4) {
            m->f464 = 0;
        } else {
            m->f464 = 1;
        }
    }
    for (i = 0; i < 8; i++) {
        m->stageEntryBits[i] = 0;
        for (j = 0; j < 8; j++) {
            m->stageEntryBits[i] |= (r->stageEntryFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 2; i++) {
        m->stageOptionBits[i] = 0;
        for (j = 0; j < 8; j++) {
            m->stageOptionBits[i] |= (r->stageOptionFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 0x3C; i++) {
        m->bestFrames0[i] = r->bestFrames[0][i];
        m->bestFrames1[i] = r->bestFrames[1][i];
        m->bestFrames2[i] = r->bestFrames[2][i];
        m->bestFrames3[i] = r->bestFrames[3][i];
    }
    for (i = 0; i < 0x1E; i++) {
        m->packedBestRank0[i] = (r->bestRank[0][i * 2] & 0xF) | ((r->bestRank[0][i * 2 + 1] & 0xF) << 4);
        m->packedBestRank1[i] = (r->bestRank[1][i * 2] & 0xF) | ((r->bestRank[1][i * 2 + 1] & 0xF) << 4);
        m->packedBestRank2[i] = (r->bestRank[2][i * 2] & 0xF) | ((r->bestRank[2][i * 2 + 1] & 0xF) << 4);
        m->packedBestRank3[i] = (r->bestRank[3][i * 2] & 0xF) | ((r->bestRank[3][i * 2 + 1] & 0xF) << 4);
    }
    for (i = 0; i < 0x14; i++) {
        m->packedDetailStatus[i] = 0;
        for (j = 0; j < 4; j++) {
            m->packedDetailStatus[i] |= (r->detailStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    for (i = 0; i < 0x2D; i++) {
        m->packedPictureStatus[i] = 0;
        for (j = 0; j < 4; j++) {
            m->packedPictureStatus[i] |= (r->pictureStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    m->screenX = displayControl->screenX;
    m->screenY = displayControl->screenY;
    m->voiceVolume = gameDisplayState[0x398];
    m->cdVolume = gameDisplayState[0x399];
    m->audioFlags = gameDisplayState[0x39A];
    m->totalDebriefEvents = r->totalDebriefEvents;
    m->totalCrashes = r->totalCrashes;
    m->selectedSaveSlot = r->selectedSaveSlot;
    m->optionBits = 0;
    if (gameDisplayState[0x39C] & 1) {
        m->optionBits = 1;
    }
    if (((int *)gameDisplayState)[0x48] & 1) {
        m->optionBits |= 2;
    }
    if (((int *)gameDisplayState)[0x48] & 2) {
        m->optionBits |= 4;
    }
    if (gameDisplayState[0x95A] == 1) {
        m->optionBits |= 8;
    }
    j = 0x10;
    p = (u8 *)m + j;
    for (; j >= 0; j--) {
        p[0x46C] = 0;
        p--;
    }
}

#ifndef REGION_JPN
const char saveRecordDataFormat[] = "pNetMcrd->my_data : %8x\n";
#endif


void packSaveRecord(void)
{
    MenuRecordBlock *src;
    McSaveRecord *dst;
    int i, j;
    u_long tail;

    dst = OVL2_DF0->workingSave;
    src = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
#ifndef REGION_JPN
    printf(saveRecordDataFormat, (u32)dst);
#endif
    dst->frames = src->totalMissionFrames;
    dst->missionSlot = (u8)gameDisplayState[0x38C];
    dst->difficulty = (u8)gameDisplayState[0x394];
    for (i = 0; i < 0x3C; i++) {
        dst->lastFrames[i] = src->lastFrames[i];
        dst->lastDebriefEventCount[i] = *(u8 *)&src->lastDebriefEventCount[i];
        dst->missionCrashes[i] = *(u8 *)&src->missionCrashes[i];
        dst->stageEntryId = (u8)gameDisplayState[0x38E];
        dst->gunId = (u8)gameDisplayState[0x3A9];
        dst->primaryWeaponId = (u8)gameDisplayState[0x3AA];
        dst->alternateWeaponId = (u8)gameDisplayState[0x3AB];
    }
    for (i = 0, j = 1; i < 0x1E; j += 2, i++) {
        u8 hi = src->lastRank[j];
        u8 lo = src->lastRank[i * 2];
        dst->packedLastRank[i] = (lo & 0xF) | ((hi & 0xF) << 4);
    }
    i = 99;
    /* Clear the last 100 bytes of the record in reverse order. */
    tail = (u_long)dst + i;
    do {
        *(u8 *)(tail + 0x11C) = 0;
        tail--;
    } while (--i >= 0);
}

typedef struct { int a, b, c, d; } Ovl2Q16;

void copyAccountToWorkingAccount(int a)
{
    Ovl2Q16 *src = (Ovl2Q16 *)OVL2_DF0->accounts[a];
    Ovl2Q16 *dst = (Ovl2Q16 *)OVL2_DF0->workingAccount;
    Ovl2Q16 *end = src + 0x48;

    do {
        *dst++ = *src++;
    } while (src != end);
}

void unpackAccountRecord(u8 *out)
{
    Ovl2McFull *m;
    MenuRecordBlock *r;
    Ovl2RecSlot *d;
    int i;
    int j;
    int o;

    m = (Ovl2McFull *)OVL2_DF0->workingAccount;
    r = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    *out = m->selectedSaveSlot;
    strcpy(((GameDisplayState *)gameDisplayState)->playerName, (char *)OVL2_DF0->workingAccount + 8);
    ((GameDisplayState *)gameDisplayState)->menuRecordBlock.saveId = ((Ovl2McFull *)OVL2_DF0->workingAccount)->saveId;
    for (i = 0; i < 0x3C; i++) {
        r->bestFrames[0][i] = m->bestFrames0[i];
        r->bestFrames[1][i] = m->bestFrames1[i];
        r->bestFrames[2][i] = m->bestFrames2[i];
        r->bestFrames[3][i] = m->bestFrames3[i];
    }
    for (i = 0; i < 0x1E; i++) {
        for (j = 0; j < 2; j++) {
            r->bestRank[0][i * 2 + j] = (m->packedBestRank0[i] >> (j * 4)) & 0xF;
            r->bestRank[1][i * 2 + j] = (m->packedBestRank1[i] >> (j * 4)) & 0xF;
            r->bestRank[2][i * 2 + j] = (m->packedBestRank2[i] >> (j * 4)) & 0xF;
            r->bestRank[3][i * 2 + j] = (m->packedBestRank3[i] >> (j * 4)) & 0xF;
        }
    }
    r->totalDebriefEvents = m->totalDebriefEvents;
    r->totalCrashes = m->totalCrashes;
    r->selectedSaveSlot = m->selectedSaveSlot;
    for (j = 0; j < 6; j++) {
        d = &m->packedPadProfiles[j];
        for (i = 0xB; i < 0x1F; i++) {
            ((Ovl2CxSlotAt *)(gameDisplayState + (j * 0x5C + i * 2)))->buttons[0] = d->buttons[i - 0xB];
        }
        o = j * 0x5C;
        ((Ovl2CxSlotAt *)(gameDisplayState + o))->options = d->options;
        ((Ovl2CxSlotAt *)(gameDisplayState + o))->flags = d->flags;
    }
    if (m->f464 == 0) {
        ((int *)gameDisplayState)[0x48] |= 4;
    } else {
        ((int *)gameDisplayState)[0x48] &= ~4;
    }
    displayControl->screenX = ((Ovl2McFull *)OVL2_DF0->workingAccount)->screenX;
    displayControl->screenY = ((Ovl2McFull *)OVL2_DF0->workingAccount)->screenY;
    gameDisplayState[0x398] = m->voiceVolume;
    gameDisplayState[0x399] = m->cdVolume;
    gameDisplayState[0x39A] = m->audioFlags;
    if (gameDisplayState[0x39A] & 1) {
        setStreamMono(1);
    } else {
        setStreamMono(0);
    }
    applyStreamMix();
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            r->stageEntryFlags[i * 8 + j] = (m->stageEntryBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            r->stageOptionFlags[i * 8 + j] = (m->stageOptionBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 0x14; i++) {
        for (j = 0; j < 4; j++) {
            r->detailStatus[i * 4 + j] = (m->packedDetailStatus[i] >> (j * 2)) & 3;
        }
    }
    for (i = 0; i < 0x2D; i++) {
        for (j = 0; j < 4; j++) {
            r->pictureStatus[i * 4 + j] = (m->packedPictureStatus[i] >> (j * 2)) & 3;
        }
    }
    if (m->optionBits & 1) {
        gameDisplayState[0x39C] |= 1;
    } else {
        gameDisplayState[0x39C] &= 0xFE;
    }
    if (m->optionBits & 2) {
        ((int *)gameDisplayState)[0x48] |= 1;
    } else {
        ((int *)gameDisplayState)[0x48] &= ~1;
    }
    if (m->optionBits & 4) {
        ((int *)gameDisplayState)[0x48] |= 2;
    } else {
        ((int *)gameDisplayState)[0x48] &= ~2;
    }
    if (m->optionBits & 8) {
        gameDisplayState[0x95A] = 1;
    } else {
        gameDisplayState[0x95A] = 0;
    }
    displayControl->requestFlags |= 2;
}

void clearMenuOccupiedAccountMask(void)
{
    OVL2_DF0->accountIndex->fields.occupied = 0;
}

void setAccountNameAndClearSaveMask(int a)
{
    if (a == -1) {
        OVL2_DF0->workingAccount->saveMask = 0;
        strcpy((char *)OVL2_DF0->workingAccount + 8, ((GameDisplayState *)gameDisplayState)->playerName);
    } else if (a < 3) {
        OVL2_DF0->accounts[a]->saveMask = 0;
        strcpy((char *)OVL2_DF0->accounts[a] + 8, ((GameDisplayState *)gameDisplayState)->playerName);
    }
}

void unpackSaveRecord(unsigned char a0)
{
    int i;
    int j;
    McSaveRecord *src;
    MenuRecordBlock *q;

    src = OVL2_DF0->saveRecords[a0];
    q = &((GameDisplayState *)gameDisplayState)->menuRecordBlock;
    q->selectedSaveSlot = a0;
    q->totalMissionFrames = src->frames;
    ((GameDisplayState *)gameDisplayState)->missionSlot = src->missionSlot;
    ((GameDisplayState *)gameDisplayState)->difficulty = src->difficulty;
    for (i = 0; i < 0x3C; i++) {
        q->lastFrames[i] = src->lastFrames[i];
        /* This first pass spans f7C and part of f9A. The next loop unpacks f7C. */
        q->lastRank[i] = ((u8 *)src + i)[0x7C];
        q->lastDebriefEventCount[i] = src->lastDebriefEventCount[i];
        q->missionCrashes[i] = src->missionCrashes[i];
        ((GameDisplayState *)gameDisplayState)->stageEntryId = src->stageEntryId;
        ((GameDisplayState *)gameDisplayState)->gunId = src->gunId;
        ((GameDisplayState *)gameDisplayState)->primaryWeaponId = src->primaryWeaponId;
        ((GameDisplayState *)gameDisplayState)->alternateWeaponId = src->alternateWeaponId;
    }
    for (i = 0, j = 1; i < 0x1E; i++) {
        q->lastRank[i * 2] = src->packedLastRank[i] & 0xF;
        q->lastRank[j] = src->packedLastRank[i] >> 4;
        j += 2;
    }
}

void allocateMenuCardBuffers(void)
{
    int i;
    int t;

    OVL2_DF0 = (MenuCardState *)allocResidentBytes(0x360);
    OVL2_DF0->accountIndex = (McAccountIndex *)allocResidentBytes(sizeof(McAccountIndex));
    for (i = 0; i < 4; i++) {
        if (i < 3)
            OVL2_DF0->accounts[i] = (Ovl2McRec *)allocResidentBytes(0x480);
        else
            OVL2_DF0->workingAccount = (Ovl2McRec *)allocResidentBytes(0x480);
    }
    for (i = 0; i < 7; i++) {
        t = (int)allocResidentBytes(0x180);
        if (i < 6)
            OVL2_DF0->saveRecords[i] = (McSaveRecord *)t;
        else
            OVL2_DF0->workingSave = (McSaveRecord *)t;
    }
}

void buildCardHeader(s32 **icons, s32 *extra)
{
    s32 *tab[4];
    s32 n;
    s32 i;
    s32 j;

    cardHeader = (CardHeader *)allocResidentBytes(sizeof(CardHeader));
    strcpy((char *)cardHeader, "SC");
    cardHeader->iconMode = 0x13;
    cardHeader->blocks = 2;
    strcpy(cardHeader->title, "\203G\201[\203X\203R\203\223\203o\203b\203g\202R\201@\203G\203\214\203N\203g\203\215\203X\203t\203B\203A");
    for (j = 2; j >= 0; j--) {
        cardHeader->f44[j] = 0;
    }
    cardHeader->f50 = 1;
    strcpy(cardHeader->marker, "CRD0");
    cardHeader->marker[4] = 0;
    cardHeader->f57 = 0;
    cardHeader->f58 = 0;
    cardHeader->f5C = 0;
    n = copyOffsetListPointers(icons, tab);
    cardHeader->iconMode = n + 0x10;
    /* Copy the shared palette, then one 128-byte image per icon frame. */
    for (j = 0; j < 8; j++) {
        *(s32 *)((u8 *)cardHeader + (j * 4 + 0x60)) = tab[0][j + 5];
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 0x20; j++) {
            *(s32 *)((u8 *)cardHeader + i * 0x80 + (j * 4 + 0x80)) = tab[i][j + 0x10];
        }
    }
    for (i = 0; i < 0x20; i++) {
        cardHeader->extra[i] = extra[i];
    }
}

int initializeMenuAccountIndex(void)
{
    int i;

    OVL2_DF0->accountIndex->fields.tag = 0x990426;
    OVL2_DF0->accountIndex->fields.occupied = 0;
    OVL2_DF0->accountIndex->fields.unk09 = 0;
    for (i = 0; i < 0x70; i++) {
        OVL2_DF0->accountIndex->fields.unk10[i] = 0;
    }
    OVL2_DF0->accountIndex->fields.writeCount = 0;
}

int resetMenuAccountIndex(void)
{
    return initializeMenuAccountIndex();
}

/* The context's six 0x5C-byte blocks at 0x15C, as a slot array. */
typedef struct { short buttons[0x20]; Ovl2SlotTail options; int flags; } Ovl2CxSlot;
typedef struct { char pad0[0x15C]; Ovl2CxSlot profiles[6]; } Ovl2CxSlots;
#define CXS ((Ovl2CxSlots *)gameDisplayState)

extern const char menuInitialName[5] __attribute__((aligned(4)));

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", menuInitialName);

/* Initialize the three accounts and the working copy with the default name,
 * empty tables, six slots copied from the context and the saved options. */
void initializeMenuAccountRecords(void)
{
    Ovl2McFull *m;
    Ovl2RecSlot *d;
    int n;
    int i;
    int j;
    u8 *p; /* walks back from the record's byte 0x10; f46C is at 0x46C of it */

    for (n = 0; n < 4; n++) {
        if (n < 3) {
            m = (Ovl2McFull *)OVL2_DF0->accounts[n];
        } else {
            m = (Ovl2McFull *)OVL2_DF0->workingAccount;
        }
        memcpy((char *)m + 8, menuInitialName, sizeof(menuInitialName));
        m->selectedSaveSlot = 0;
        m->f16 = 0;
        for (i = 0; i < 0x3C; i++) {
            m->bestFrames3[i] = 0;
            m->bestFrames2[i] = 0;
            m->bestFrames1[i] = 0;
            m->bestFrames0[i] = 0;
            /* Each pass clears 60 bytes per 30-byte rank row. The overlapping
             * stores reach through account byte 0x297, into picture status. */
            ((u8 *)m + i)[0x202] = 0;
            ((u8 *)m + i)[0x220] = 0;
            ((u8 *)m + i)[0x23E] = 0;
            ((u8 *)m + i)[0x25C] = 0;
        }
        m->totalDebriefEvents = 0;
        m->totalCrashes = 0;
        for (i = 0; i < 6; i++) {
            d = &m->packedPadProfiles[i];
            for (j = 0; j < 0x14; j++) {
                d->buttons[j] = CXS->profiles[i].buttons[j + 0xB];
            }
            d->options = CXS->profiles[i].options;
            d->flags = CXS->profiles[i].flags;
        }
        m->audioFlags = 0;
        m->voiceVolume = 0xCC;
        m->cdVolume = 0xCC;
        m->screenY = 0;
        m->screenX = 0;
        m->f16 = 0;
        if (((int *)gameDisplayState)[0x48] & 4) {
            m->f464 = 0;
        } else {
            m->f464 = 1;
        }
        m->optionBits = 0;
        if (*(u8 *)(gameDisplayState + 0x39C) & 1) {
            m->optionBits = 1;
        }
        if (((int *)gameDisplayState)[0x48] & 1) {
            m->optionBits |= 2;
        }
        if (((int *)gameDisplayState)[0x48] & 2) {
            m->optionBits |= 4;
        }
        if (*(u8 *)(gameDisplayState + 0x95A) == 1) {
            m->optionBits |= 8;
        }
        for (i = 0x10, p = (u8 *)m + i; i >= 0; i--, p--) {
            p[0x46C] = 0;
        }
    }
}

void resetMenuAccountRecords(void) {
    initializeMenuAccountRecords();
}

void menuCardResetNoOp(void) {
}


void resetMenuCardState(void)
{
    MenuCardState *p;
    s16 i;

    OVL2_DF0->retryCount = 0;
    OVL2_DF0->retryCountInitialized = 0;
    OVL2_DF0->f35C = 0;
    initializeMenuAccountIndex();
    initializeMenuAccountRecords();
    menuCardResetNoOp();
    resetMenuCardPorts();
    OVL2_DF0->f320 = 0;
    OVL2_DF0->f4C = 0;
    OVL2_DF0->f4E = 0;
    OVL2_DF0->readSlot = 0;
    OVL2_DF0->f52 = 0;
    OVL2_DF0->transferPending = 0;
    OVL2_DF0->f334 = 0;
    strcpy(OVL2_DF0->f338, "empty account");
    strcpy(OVL2_DF0->saveFilePaths[0], "bu00:BISLPSP02020AC3ES");
    strcpy(OVL2_DF0->saveFilePaths[1], "bu10:BISLPSP02020AC3ES");
    p = OVL2_DF0;
    for (i = 0; i < 2; i++) {
        p->infoOrClearResult[i] = 2;
        p->loadResult[i] = 2;
    }
}

void openMenuCardEvents(void)
{
    EnterCriticalSection();
    OVL2_DF0->events[0] = OpenEvent(0xF4000001, 4, 0x2000, 0);
    OVL2_DF0->events[1] = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    OVL2_DF0->events[2] = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    OVL2_DF0->events[3] = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    OVL2_DF0->events[4] = OpenEvent(0xF0000011, 4, 0x2000, 0);
    OVL2_DF0->events[5] = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    OVL2_DF0->events[6] = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    EnableEvent(OVL2_DF0->events[0]);
    EnableEvent(OVL2_DF0->events[1]);
    EnableEvent(OVL2_DF0->events[2]);
    EnableEvent(OVL2_DF0->events[3]);
    EnableEvent(OVL2_DF0->events[4]);
    EnableEvent(OVL2_DF0->events[5]);
    EnableEvent(OVL2_DF0->events[6]);
    ExitCriticalSection();
}

void requestMenuCardPollingStop(void)
{
    OVL2_DF0->pollingEnabled = 0;
}

void initializeMenuCardState(void)
{
    allocateMenuCardBuffers();
    openMenuCardEvents();
    resetMenuCardState();
}

void closeMenuCardEventHandles(void)
{
    EnterCriticalSection();
    CloseEvent(OVL2_DF0->events[0]);
    CloseEvent(OVL2_DF0->events[1]);
    CloseEvent(OVL2_DF0->events[2]);
    CloseEvent(OVL2_DF0->events[3]);
    CloseEvent(OVL2_DF0->events[4]);
    CloseEvent(OVL2_DF0->events[5]);
    CloseEvent(OVL2_DF0->events[6]);
    ExitCriticalSection();
}

void func_800E4254(void) {
}

const char *saveSlotName(int a)
{
    if (a == 0) {
        return OVL2_DF0->workingAccount->name;
    }
    if (a >= 4) {
        return "";
    }
    return OVL2_DF0->accounts[a - 1]->name;
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveDifficultyText03);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveDifficultyText02);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveDifficultyText01);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/account_records", saveDifficultyText00);

int isAccountSaveSlotOccupied(int idx, int sh)
{
    if (idx == -1) {
        return ((s16)OVL2_DF0->workingAccount->saveMask >> sh) & 1;
    }
    return ((s16)OVL2_DF0->accounts[idx]->saveMask >> sh) & 1;
}

short func_800E430C(void) {
    return *(short *)((int)OVL2_DF0 + 0x4E);
}

int isMenuAccountOccupied(int a0)
{
    if ((unsigned)a0 >= 3) {
        return -1;
    } else {
        char *q = (char *)OVL2_DF0->accountIndex;
        return (q[8] >> a0) & 1;
    }
}

extern char *saveDifficultyNames[];

char *saveDifficultyLabel(int a)
{
    return saveDifficultyNames[OVL2_DF0->saveRecords[a & 0xFF]->difficulty];
}

int workingSaveDifficulty(void)
{
    return OVL2_DF0->workingSave->difficulty;
}

static const char saveTimeFormat[] = "%3d:%2d:%2d";

extern char menuSaveTimeText[];

char *formatMenuSaveTime(int idx)
{
    int frames;
    int i;
    int hours;
    int minutes;
    char *buffer;
    const char *fmt;

    frames = OVL2_DF0->saveRecords[idx & 0xFF]->frames;
    /* PERFRAME(timer): At 30 frames per second the display stops at 999:59:59. */
    if (frames > 107999999)
        frames = 107999999;
    if (frames < 0)
        frames = 0;
    buffer = menuSaveTimeText;
    fmt = saveTimeFormat;
    hours = frames / 108000;
    minutes = frames / 1800;
    sprintf(buffer, fmt, hours, minutes - hours * 60,
                  frames / 30 - minutes * 60);
    for (i = 0; i < 12; i++) {
        if (menuSaveTimeText[i] == ' ')
            menuSaveTimeText[i] = '0';
    }
    return menuSaveTimeText;
}

extern char *saveMissionNames[];

char *saveMissionLabel(int a)
{
    return saveMissionNames[OVL2_DF0->saveRecords[a & 0xFF]->missionSlot];
}

extern char *saveFactionNames[];
extern unsigned char saveMissionFactions[];

char *saveFactionLabel(int a)
{
    McSaveRecord *r = OVL2_DF0->saveRecords[a & 0xFF];
    return saveFactionNames[saveMissionFactions[r->missionSlot]];
}

const char *emptyMenuText(void)
{
    return "";
}

int menuOccupiedAccountMask(void)
{
    return OVL2_DF0->accountIndex->fields.occupied;
}

int workingAccountSaveMask(void) {
    return (s16)OVL2_DF0->workingAccount->saveMask;
}

extern char *saveShortDifficultyNames[];

char *shortDifficultyLabel(int a)
{
    return saveShortDifficultyNames[((unsigned char *)OVL2_DF0->accounts[a])[0x464]];
}

int workingAccountAudioFlagsAddress(void) {
    return (int)OVL2_DF0->workingAccount + 0x45C;
}

int workingAccountVoiceVolumeAddress(void)
{
    return (int)OVL2_DF0->workingAccount + 0x45D;
}

int workingAccountCdVolumeAddress(void) {
    return (int)OVL2_DF0->workingAccount + 0x45E;
}

int workingAccountScreenXAddress(void) {
    return (int)OVL2_DF0->workingAccount + 0x460;
}

void setWorkingSaveDifficulty(char a0)
{
    OVL2_DF0->workingSave->difficulty = a0;
}

void setWorkingAccountAudioFlags(char value)
{
    char *p = (char *)OVL2_DF0->workingAccount;
    p[0x45C] = value;
}

void setWorkingAccountVoiceVolume(char val) {
    ((Ovl2McFull *)OVL2_DF0->workingAccount)->voiceVolume = val;
}

void setWorkingAccountCdVolume(char val)
{
    ((Ovl2McFull *)OVL2_DF0->workingAccount)->cdVolume = val;
}

int findCurrentPlayerAccount(void) {
    int i;

    for (i = 0; i < 3; i++) {
        if ((OVL2_DF0->accountIndex->fields.occupied >> i) & 1) {
            if (strcmp(OVL2_DF0->accounts[i]->name, ((GameDisplayState *)gameDisplayState)->playerName) == 0) {
                if (OVL2_DF0->accounts[i]->saveId == ((GameDisplayState *)gameDisplayState)->menuRecordBlock.saveId) {
                    return i;
                }
            }
        }
    }
    return -1;
}

int stepCardFormat(int a)
{
    int s;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    s = func_800AD808(a << 4);
    resetMenuCardPorts();
    if (s == 1) {
        return 1;
    }
    return -1;
}

int stepSaveFileCreation(int a)
{
    int fd;

    if (stopMenuCardPollingAndCheckIdle() == 0) {
        return 0;
    }
    fd = open((char *)OVL2_DF0 + (a * 26 + 0x2B4), 0x20200);
    OVL2_DF0->fileDescriptor = fd;
    if (fd == -1) {
        close(-1);
        resetMenuCardPorts();
        return -1;
    }
    close(fd);
    resetMenuCardPorts();
    return 1;
}

void updateMenuCardPortPolling(void)
{
    int port;

    port = OVL2_DF0->pollingPort;
    switch (OVL2_DF0->pollStep[port]) {
    case 0:
        OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
        break;
    case 1:
        drainMenuCardEvents();
        _card_info(port << 4);
        OVL2_DF0->pollStep[port] = 2;
        OVL2_DF0->infoPollCountdown = 300;
        break;
    case 2:
        OVL2_DF0->pollEventResult[port] = pollMenuCardEvent(port, 3);
        if (OVL2_DF0->infoPollCountdown < 0)
            OVL2_DF0->pollStep[port] = 1;
        else
            OVL2_DF0->infoPollCountdown--;
        break;
    case 3:
        switch (OVL2_DF0->infoOrClearResult[port] = OVL2_DF0->pollEventResult[port]) {
        case 0:
            if (OVL2_DF0->statusReady[port] == 1) {
                if (OVL2_DF0->pollingEnabled != 0)
                    OVL2_DF0->pollStep[port] = 1;
                else
                    OVL2_DF0->pollStep[port] = 0;
                OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            } else {
                drainMenuCardClearEvents();
                _card_clear(port << 4);
                OVL2_DF0->pollStep[port] = 4;
            }
            break;
        case 2:
            if (OVL2_DF0->pollRetryCount[port] > 0x10) {
                OVL2_DF0->statusReady[port] = 1;
            } else {
                OVL2_DF0->statusReady[port] = 0;
                OVL2_DF0->pollRetryCount[port]++;
            }
            if (OVL2_DF0->pollingEnabled != 0)
                OVL2_DF0->pollStep[port] = 1;
            else
                OVL2_DF0->pollStep[port] = 0;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            OVL2_DF0->fileOpenSucceeded[port] = 0;
            break;
        case 3:
            OVL2_DF0->infoOrClearResult[port] = 0;
            drainMenuCardClearEvents();
            _card_clear(port << 4);
            OVL2_DF0->pollStep[port] = 4;
            OVL2_DF0->statusReady[port] = 0;
            OVL2_DF0->pollRetryCount[port] = 0;
            break;
        case 1:
            if (OVL2_DF0->pollRetryCount[port] > 0x10) {
                OVL2_DF0->statusReady[port] = 1;
            } else {
                OVL2_DF0->statusReady[port] = 0;
                OVL2_DF0->pollRetryCount[port]++;
            }
            if (OVL2_DF0->pollingEnabled == 1)
                OVL2_DF0->pollStep[port] = 1;
            else
                OVL2_DF0->pollStep[port] = 0;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            break;
        default:
            OVL2_DF0->statusReady[port] = 1;
            OVL2_DF0->pollStep[port] = 1;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            break;
        }
        break;
    case 4:
        do {
            OVL2_DF0->pollEventResult[port] = pollMenuCardClearEvent(port, 5);
        } while (OVL2_DF0->pollEventResult[port] == 0xFF);
        break;
    case 5:
        OVL2_DF0->infoOrClearResult[port] = OVL2_DF0->pollEventResult[port];
        drainMenuCardEvents();
        _card_load(port << 4);
        OVL2_DF0->pollStep[port] = 6;
        break;
    case 6:
        OVL2_DF0->pollEventResult[port] = pollMenuCardEvent(port, 7);
        break;
    case 7:
        OVL2_DF0->loadResult[port] = OVL2_DF0->pollEventResult[port];
        OVL2_DF0->statusReady[port] = 1;
        switch (OVL2_DF0->loadResult[port]) {
        case 0:
            OVL2_DF0->pollStep[port] = 8;
            break;
        case 1:
        case 2:
            if (OVL2_DF0->pollRetryCount[port] > 0x10) {
                OVL2_DF0->statusReady[port] = 1;
            } else {
                OVL2_DF0->statusReady[port] = 0;
                OVL2_DF0->pollRetryCount[port]++;
            }
            OVL2_DF0->pollStep[port] = 1;
            break;
        case 3:
            OVL2_DF0->statusReady[port] = 1;
            OVL2_DF0->pollStep[port] = 1;
            OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
            break;
        }
        break;
    case 8:
        if ((OVL2_DF0->fileDescriptor = open(OVL2_DF0->saveFilePaths[port], 0x8001)) != -1)
            OVL2_DF0->fileOpenSucceeded[port] = 1;
        close(OVL2_DF0->fileDescriptor);
        OVL2_DF0->pollStep[port] = 1;
        OVL2_DF0->statusReady[port] = 1;
        OVL2_DF0->pollingPort = 1 - OVL2_DF0->pollingPort;
        break;
    }
}
