#include "ovl1/title_load.h"

s32 requestCardPollingStop(void)
{
    TitleCardState *p = cardState;

    p->pollingEnabled = 0;
    if (p->port0PollStep != 0) {
        return 0;
    }
    return p->port1PollStep == 0;
}

s32 getCardPortStatus(s32 i)
{
    if (cardState->statusReady[i] == 0) {
        if (cardState->cardEvent[i] != 2) {
            return 0;
        }
        return 6;
    }
    switch (cardState->cardEvent[i]) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 0:
    case 3:
        switch (cardState->loadEvent[i]) {
        case 0:
            if (cardState->saveFileFound[i] == 1) {
                return 5;
            }
            if (cardState->saveFileFound[i] == 0) {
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

s32 pollCardEvent(s32 port, s32 nextPollStep)
{
    if (TestEvent(cardState->events[0]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 0;
    }
    if (TestEvent(cardState->events[1]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 1;
    }
    if (TestEvent(cardState->events[2]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 2;
    }
    if (TestEvent(cardState->events[3]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 3;
    }
    return -1;
}

void drainCardEvents(void) {
    TitleCardState *p;

    p = cardState;
    TestEvent(p->events[0]);
    p = cardState;
    TestEvent(p->events[1]);
    p = cardState;
    TestEvent(p->events[2]);
    p = cardState;
    TestEvent(p->events[3]);
}

void drainCardClearEvents(void)
{
    TitleCardState *p = cardState;

    TestEvent(p->events[4]);
    p = cardState;
    TestEvent(p->events[5]);
    p = cardState;
    TestEvent(p->events[6]);
    p = cardState;
    TestEvent(p->events[7]);
}

s32 pollCardClearEvent(s32 port, s32 nextPollStep)
{
    if (TestEvent(cardState->events[4]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 0;
    }
    if (TestEvent(cardState->events[5]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 1;
    }
    if (TestEvent(cardState->events[6]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 2;
    }
    if (TestEvent(cardState->events[7]) == 1) {
        ((u8 *)cardState + port)[0x34C] = nextPollStep;
        return 3;
    }
    return -1;
}

s32 getSaveIdFromVSync(void)
{
    return gameDisplayState->vsyncTick;
}

void copyWorkingAccountNameToPlayer(void)
{
    strcpy(gameDisplayState->playerName, cardState->workingAccount + 8);
}

void copyPlayerNameToWorkingAccount(void)
{
    strcpy(cardState->workingAccount + 8, gameDisplayState->playerName);
}

extern void setStreamMono(s32);
extern void applyStreamMix(void);
extern DisplayControl *displayControl;

/* The game context's fields this file reads that GameDisplayState leaves unnamed. */
typedef struct {
    u16 buttons[0x20];
    Str24 options;
    s32 flags;
} Ovl1Pilot;

typedef struct {
    char pad0[0x15C];
    Ovl1Pilot profiles[6];
} Ovl1Context;

/* The bit-packed runs of a slot record that TitleSaveSlot leaves as padding. */
typedef struct {
    char pad0[0x18];
    u8 stageOptionBits[2];    /* one bit per entry of the context's f58 */
    u8 stageEntryBits[8];    /* one bit per entry of f18 */
    char pad22[0x258];
    u8 packedDetailStatus[0x14]; /* two bits per entry of detailStatus */
    u8 packedPictureStatus[0x2D]; /* two bits per entry of f43C */
} Ovl1SlotBits;

#define BITS(slot) ((Ovl1SlotBits *)(slot))
#define CTX ((Ovl1Context *)gameDisplayState)

/* Pack the game context into the working memory-card slot. */
void packWorkingAccount(void)
{
    TitleSaveSlot *slot = (TitleSaveSlot *)cardState->workingAccount;
    GameDisplayState *ctx = gameDisplayState;
    MenuRecordBlock *q = &ctx->menuRecordBlock;
    s32 i;
    s32 j;

    slot->saveId = gameDisplayState->menuRecordBlock.saveId;
    for (j = 0; j < 6; j++) {
        TitleSlotControls *dst = &slot->controls[j];

        for (i = 0xB; i < 0x1F; i++) {
            dst->savedButtons[i - 0xB] = CTX->profiles[j].buttons[i];
        }
        dst->options = CTX->profiles[j].options;
        dst->flags = CTX->profiles[j].flags;
        if (gameDisplayState->input.flags & 4) {
            slot->f464 = 0;
        } else {
            slot->f464 = 1;
        }
    }
    for (i = 0; i < 8; i++) {
        BITS(slot)->stageEntryBits[i] = 0;
        for (j = 0; j < 8; j++) {
            BITS(slot)->stageEntryBits[i] |= (q->stageEntryFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 2; i++) {
        BITS(slot)->stageOptionBits[i] = 0;
        for (j = 0; j < 8; j++) {
            BITS(slot)->stageOptionBits[i] |= (q->stageOptionFlags[i * 8 + j] & 1) << j;
        }
    }
    for (i = 0; i < 0x3C; i++) {
        slot->bestFrames0[i] = q->bestFrames[0][i];
        slot->bestFrames1[i] = q->bestFrames[1][i];
        slot->bestFrames2[i] = q->bestFrames[2][i];
        slot->bestFrames3[i] = q->bestFrames[3][i];
    }
    for (i = 0; i < 0x1E; i++) {
        slot->packedBestRank0[i] = (q->bestRank[0][i * 2] & 0xF) | ((q->bestRank[0][i * 2 + 1] & 0xF) << 4);
        slot->packedBestRank1[i] = (q->bestRank[1][i * 2] & 0xF) | ((q->bestRank[1][i * 2 + 1] & 0xF) << 4);
        slot->packedBestRank2[i] = (q->bestRank[2][i * 2] & 0xF) | ((q->bestRank[2][i * 2 + 1] & 0xF) << 4);
        slot->packedBestRank3[i] = (q->bestRank[3][i * 2] & 0xF) | ((q->bestRank[3][i * 2 + 1] & 0xF) << 4);
    }
    for (i = 0; i < 0x14; i++) {
        BITS(slot)->packedDetailStatus[i] = 0;
        for (j = 0; j < 4; j++) {
            BITS(slot)->packedDetailStatus[i] |= (q->detailStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    for (i = 0; i < 0x2D; i++) {
        BITS(slot)->packedPictureStatus[i] = 0;
        for (j = 0; j < 4; j++) {
            BITS(slot)->packedPictureStatus[i] |= (q->pictureStatus[i * 4 + j] & 3) << (j * 2);
        }
    }
    slot->screenX = ((s32 *)displayControl)[2];
    slot->screenY = ((s32 *)displayControl)[3];
    slot->voiceVolume = gameDisplayState->voiceVolume;
    slot->cdVolume = gameDisplayState->cdVolume;
    slot->audioFlags = gameDisplayState->audioFlags;
    slot->totalDebriefEvents = q->totalDebriefEvents;
    slot->totalCrashes = q->totalCrashes;
    slot->fileCursor = q->selectedSaveSlot;
    slot->optionFlags = 0;
    if (gameDisplayState->inputPanelEnabled & 1) {
        slot->optionFlags = 1;
    }
    if (gameDisplayState->input.flags & 1) {
        slot->optionFlags |= 2;
    }
    if (gameDisplayState->input.flags & 2) {
        slot->optionFlags |= 4;
    }
    if (gameDisplayState->radarMapDisabled == 1) {
        slot->optionFlags |= 8;
    }
    {
        u8 *p; /* walks back from the slot's byte 0x10; f46C is at 0x46C of it */

        for (j = 0x10, p = (u8 *)slot + j; j >= 0; j--, p--) {
            p[0x46C] = 0;
        }
    }
}

void packWorkingSaveRecord(void)
{
    s32 i;
    McSaveRecord *dst = cardState->workingSave;
    MenuRecordBlock *q = &gameDisplayState->menuRecordBlock;

#ifndef REGION_JPN
    printf("pMcrd->my_data : %8x\n", (u32)dst);
#endif
    dst->frames = q->totalMissionFrames;
    dst->missionSlot = gameDisplayState->missionSlot;
    dst->difficulty = gameDisplayState->difficulty;
    for (i = 0; i < 0x3C; i++) {
        dst->lastFrames[i] = q->lastFrames[i];
        dst->lastDebriefEventCount[i] = q->lastDebriefEventCount[i];
        dst->missionCrashes[i] = q->missionCrashes[i];
        dst->stageEntryId = gameDisplayState->stageEntryId;
        dst->gunId = gameDisplayState->gunId;
        dst->primaryWeaponId = gameDisplayState->primaryWeaponId;
        dst->alternateWeaponId = gameDisplayState->alternateWeaponId;
    }
    for (i = 0; i < 0x1E; i++) {
        dst->packedLastRank[i] = (q->lastRank[i * 2] & 0xF) | ((q->lastRank[i * 2 + 1] & 0xF) << 4);
    }
    for (i = 0; i < 100; i++) {
        dst->f11C[i] = 0;
    }
}

void copyTitleAccountToWorkingAccount(int accountSlot)
{
    *(TitleSaveSlot *)cardState->workingAccount = *(TitleSaveSlot *)cardState->accounts[accountSlot];
}

/* Unpack the loaded memory-card slot into the game context. */
void unpackWorkingAccount(u8 *fileCursorOut)
{
    TitleSaveSlot *slot = (TitleSaveSlot *)cardState->workingAccount;
    GameDisplayState *ctx = gameDisplayState;
    MenuRecordBlock *q = &ctx->menuRecordBlock;
    s32 i;
    s32 j;

    *fileCursorOut = slot->fileCursor;
    strcpy(gameDisplayState->playerName, cardState->workingAccount + 8);
    gameDisplayState->menuRecordBlock.saveId = ((TitleSaveSlot *)cardState->workingAccount)->saveId;
    for (i = 0; i < 0x3C; i++) {
        q->bestFrames[0][i] = slot->bestFrames0[i];
        q->bestFrames[1][i] = slot->bestFrames1[i];
        q->bestFrames[2][i] = slot->bestFrames2[i];
        q->bestFrames[3][i] = slot->bestFrames3[i];
    }
    for (i = 0; i < 0x1E; i++) {
        for (j = 0; j < 2; j++) {
            q->bestRank[0][i * 2 + j] = (slot->packedBestRank0[i] >> (j * 4)) & 0xF;
            q->bestRank[1][i * 2 + j] = (slot->packedBestRank1[i] >> (j * 4)) & 0xF;
            q->bestRank[2][i * 2 + j] = (slot->packedBestRank2[i] >> (j * 4)) & 0xF;
            q->bestRank[3][i * 2 + j] = (slot->packedBestRank3[i] >> (j * 4)) & 0xF;
        }
    }
    q->totalDebriefEvents = slot->totalDebriefEvents;
    q->totalCrashes = slot->totalCrashes;
    q->selectedSaveSlot = slot->fileCursor;
    for (j = 0; j < 6; j++) {
        TitleSlotControls *src = &slot->controls[j];

        for (i = 0xB; i < 0x1F; i++) {
            CTX->profiles[j].buttons[i] = src->savedButtons[i - 0xB];
        }
        CTX->profiles[j].options = src->options;
        CTX->profiles[j].flags = src->flags;
    }
    if (slot->f464 == 0) {
        gameDisplayState->input.flags |= 4;
    } else {
        gameDisplayState->input.flags &= ~4;
    }
    ((s32 *)displayControl)[2] = (s16)((TitleSaveSlot *)cardState->workingAccount)->screenX;
    ((s32 *)displayControl)[3] = (s16)((TitleSaveSlot *)cardState->workingAccount)->screenY;
    gameDisplayState->voiceVolume = slot->voiceVolume;
    gameDisplayState->cdVolume = slot->cdVolume;
    gameDisplayState->audioFlags = slot->audioFlags;
    if (gameDisplayState->audioFlags & 1) {
        setStreamMono(1);
    } else {
        setStreamMono(0);
    }
    applyStreamMix();
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            q->stageEntryFlags[i * 8 + j] = (BITS(slot)->stageEntryBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            q->stageOptionFlags[i * 8 + j] = (BITS(slot)->stageOptionBits[i] >> j) & 1;
        }
    }
    for (i = 0; i < 0x14; i++) {
        for (j = 0; j < 4; j++) {
            q->detailStatus[i * 4 + j] = (BITS(slot)->packedDetailStatus[i] >> (j * 2)) & 3;
        }
    }
    for (i = 0; i < 0x2D; i++) {
        for (j = 0; j < 4; j++) {
            q->pictureStatus[i * 4 + j] = (BITS(slot)->packedPictureStatus[i] >> (j * 2)) & 3;
        }
    }
    if (slot->optionFlags & 1) {
        gameDisplayState->inputPanelEnabled |= 1;
    } else {
        gameDisplayState->inputPanelEnabled &= ~1;
    }
    if (slot->optionFlags & 2) {
        gameDisplayState->input.flags |= 1;
    } else {
        gameDisplayState->input.flags &= ~1;
    }
    if (slot->optionFlags & 4) {
        gameDisplayState->input.flags |= 2;
    } else {
        gameDisplayState->input.flags &= ~2;
    }
    if (slot->optionFlags & 8) {
        gameDisplayState->radarMapDisabled = 1;
    } else {
        gameDisplayState->radarMapDisabled = 0;
    }
    displayControl->requestFlags |= 2;
}

char *clearOccupiedAccountMask(void)
{
    char *p;

    p = (char *)cardState->accountIndex;
    p[8] = 0;
    return p;
}

void setTitleAccountNameAndClearSaveMask(int idx)
{
    if (idx == -1)
    {
        ((TitleSaveSlot *)cardState->workingAccount)->saveMask = 0;
        strcpy(cardState->workingAccount + 8, gameDisplayState->playerName);
    }
    else if (idx < 3)
    {
        ((TitleSaveSlot *)cardState->accounts[idx])->saveMask = 0;
        strcpy((char *)cardState->accounts[idx] + 8, gameDisplayState->playerName);
    }
}

void unpackTitleSaveRecord(u8 saveSlot)
{
    s32 i;
    McSaveRecord *src = cardState->saveRecords[saveSlot];
    MenuRecordBlock *q = &gameDisplayState->menuRecordBlock;

    q->selectedSaveSlot = saveSlot;
    q->totalMissionFrames = src->frames;
    gameDisplayState->missionSlot = src->missionSlot;
    gameDisplayState->difficulty = src->difficulty;
    for (i = 0; i < 0x3C; i++) {
        q->lastFrames[i] = src->lastFrames[i];
        /* This first pass spans f7C and part of f9A. The next loop unpacks f7C. */
        q->lastRank[i] = ((u8 *)src + i)[0x7C];
        q->lastDebriefEventCount[i] = src->lastDebriefEventCount[i];
        q->missionCrashes[i] = src->missionCrashes[i];
        gameDisplayState->stageEntryId = src->stageEntryId;
        gameDisplayState->gunId = src->gunId;
        gameDisplayState->primaryWeaponId = src->primaryWeaponId;
        gameDisplayState->alternateWeaponId = src->alternateWeaponId;
    }
    for (i = 0; i < 0x1E; i++) {
        q->lastRank[i * 2] = src->packedLastRank[i] & 0xF;
        q->lastRank[i * 2 + 1] = src->packedLastRank[i] >> 4;
    }
}

void allocateCardBuffers(void)
{
    s32 i;
    McSaveRecord *p;

    cardState = allocResidentBytes(sizeof(TitleCardState));
    cardState->accountIndex = allocResidentBytes(sizeof(McAccountIndex));
    for (i = 0; i < 4; i++) {
        if (i < 3) {
            cardState->accounts[i] = allocResidentBytes(sizeof(TitleSaveSlot));
        } else {
            cardState->workingAccount = allocResidentBytes(sizeof(TitleSaveSlot));
        }
    }
    for (i = 0; i < 7; i++) {
        p = allocResidentBytes(sizeof(McSaveRecord));
        if (i < 6) {
            cardState->saveRecords[i] = p;
        } else {
            cardState->workingSave = p;
        }
    }
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(TitleCardState) == 0x360, "card state extent");
_Static_assert(sizeof(McSaveRecord) == 0x180, "preview extent");
_Static_assert(sizeof(CardHeader) == 0x280, "card header extent");
_Static_assert(__builtin_offsetof(CardHeader, palette) == 0x60, "icon palette");
_Static_assert(__builtin_offsetof(CardHeader, frames) == 0x80, "icon frames");
_Static_assert(__builtin_offsetof(CardHeader, extra) == 0x200, "trailing record");
_Static_assert(sizeof(TitleSaveSlot) == 0x480, "slot extent");
_Static_assert(__builtin_offsetof(TitleSaveSlot, controls) == 0x2C4, "pilot records");
#endif

void buildCardHeader(s32 **icons, s32 *extra)
{
    s32 *tab[4];
    s32 n;
    s32 i;
    s32 j;

    cardHeader = allocResidentBytes(sizeof(CardHeader));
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
    n = resolveCardIconFrames(icons, tab);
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

void initializeCardIndex(void)
{
    s32 i;

    cardState->accountIndex->fields.tag = 0x990426;
    cardState->accountIndex->fields.occupied = 0;
    cardState->accountIndex->fields.unk09 = 0;
    for (i = 0; i < 0x70; i++) {
        cardState->accountIndex->fields.unk10[i] = 0;
    }
    cardState->accountIndex->fields.writeCount = 0;
}

void resetCardIndex(void)
{
    initializeCardIndex();
}

extern const char accountInitialName[5] __attribute__((aligned(4)));

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_accounts", accountInitialName);

void initializeCardSlots(void)
{
    TitleSaveSlot *p;
    s32 k;
    s32 i;
    s32 j;

    /* Three accounts and the working copy. */
    for (k = 0; k < 4; k++) {
        if (k < 3) {
            p = (TitleSaveSlot *)cardState->accounts[k];
        } else {
            p = (TitleSaveSlot *)cardState->workingAccount;
        }
        memcpy(p->playerName, accountInitialName, sizeof(accountInitialName));
        p->fileCursor = 0;
        p->saveMask = 0;
        /* Four overlapping 60-byte clears also reach the packed fields at 0x27A. */
        for (i = 0; i < 0x3C; i++) {
            p->bestFrames3[i] = 0;
            p->bestFrames2[i] = 0;
            p->bestFrames1[i] = 0;
            p->bestFrames0[i] = 0;
            ((u8 *)p + i)[0x202] = 0;
            ((u8 *)p + i)[0x220] = 0;
            ((u8 *)p + i)[0x23E] = 0;
            ((u8 *)p + i)[0x25C] = 0;
        }
        p->totalDebriefEvents = 0;
        p->totalCrashes = 0;
        for (i = 0; i < 6; i++) {
            TitleSlotControls *dst = &p->controls[i];

            for (j = 0; j < 20; j++) {
                dst->savedButtons[j] = CTX->profiles[i].buttons[j + 11];
            }
            dst->options = CTX->profiles[i].options;
            dst->flags = CTX->profiles[i].flags;
        }
        p->audioFlags = 0;
        p->voiceVolume = 0xCC;
        p->cdVolume = 0xCC;
        p->screenY = 0;
        p->screenX = 0;
        p->saveMask = 0;
        if (gameDisplayState->input.flags & 4) {
            p->f464 = 0;
        } else {
            p->f464 = 1;
        }
        p->optionFlags = 0;
        if (gameDisplayState->inputPanelEnabled & 1) {
            p->optionFlags = 1;
        }
        if (gameDisplayState->input.flags & 1) {
            p->optionFlags |= 2;
        }
        if (gameDisplayState->input.flags & 2) {
            p->optionFlags |= 4;
        }
        if (gameDisplayState->radarMapDisabled == 1) {
            p->optionFlags |= 8;
        }
        {
            unsigned long cursor;

            i = 0x10;
            cursor = (unsigned long)p + i;
            for (; i >= 0; i--) {
                *(u8 *)(cursor + 0x46C) = 0;
                cursor--;
            }
        }
    }
}

void resetCardSlots(void)
{
    initializeCardSlots();
}

void cardResetNoOp(void) {
}

void resetCardState(void)
{
    TitleCardState *p;
    s16 i;

    cardState->retryCount = 0;
    cardState->retryCountInitialized = 0;
    cardState->f35C = 0;
    initializeCardIndex();
    initializeCardSlots();
    cardResetNoOp();
    resetCardPorts();
    cardState->f320 = 0;
    cardState->f4C = 0;
    cardState->f4E = 0;
    cardState->readSlot = 0;
    cardState->f52 = 0;
    cardState->transferPending = 0;
    cardState->f334 = 0;
    strcpy(cardState->emptyAccountName, "empty account");
    strcpy(cardState->saveFilePaths[0], "bu00:BISLPSP02020AC3ES");
    strcpy(cardState->saveFilePaths[1], "bu10:BISLPSP02020AC3ES");
    p = cardState;
    for (i = 0; i < 2; i++) {
        p->cardEvent[i] = 2;
        p->loadEvent[i] = 2;
    }
}

void openTitleCardEvents(void)
{
    EnterCriticalSection();
    cardState->events[0] = OpenEvent(0xF4000001, 4, 0x2000, 0);
    cardState->events[1] = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    cardState->events[2] = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    cardState->events[3] = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    cardState->events[4] = OpenEvent(0xF0000011, 4, 0x2000, 0);
    cardState->events[5] = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    cardState->events[6] = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    EnableEvent(cardState->events[0]);
    EnableEvent(cardState->events[1]);
    EnableEvent(cardState->events[2]);
    EnableEvent(cardState->events[3]);
    EnableEvent(cardState->events[4]);
    EnableEvent(cardState->events[5]);
    EnableEvent(cardState->events[6]);
    ExitCriticalSection();
}

void disableCardPolling(void)
{
    cardState->pollingEnabled = 0;
}

void initializeCardState(void)
{
    allocateCardBuffers();
    openTitleCardEvents();
    resetCardState();
}

void closeMenuCardEvents(void) {
    TitleCardState *v;

    EnterCriticalSection();
    v = cardState;
    CloseEvent(v->events[0]);
    v = cardState;
    CloseEvent(v->events[1]);
    v = cardState;
    CloseEvent(v->events[2]);
    v = cardState;
    CloseEvent(v->events[3]);
    v = cardState;
    CloseEvent(v->events[4]);
    v = cardState;
    CloseEvent(v->events[5]);
    v = cardState;
    CloseEvent(v->events[6]);
    ExitCriticalSection();
}

void func_800D5968(void) {
}

char *getAccountDisplayName(s32 nameIndex)
{
    if (nameIndex == 0) {
        return cardState->workingAccount + 8;
    }
    if (nameIndex >= 4) {
        return "";
    }
    return cardState->accounts[nameIndex - 1] + 8;
}

extern const char veryHardLabel[], hardLabel[], normalLabel[];
extern const char easyLabel[];

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_accounts", veryHardLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_accounts", hardLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_accounts", normalLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_accounts", easyLabel);

int isTitleAccountSaveSlotOccupied(int idx, int shift)
{
    if (idx == -1) {
        return (((TitleSaveSlot *)cardState->workingAccount)->saveMask >> shift) & 1;
    }
    return (((TitleSaveSlot *)cardState->accounts[idx])->saveMask >> shift) & 1;
}

int func_800D5A20(void)
{
    return cardState->f4E;
}

int getAccountSlotBit(int a0)
{
    u8 *p;

    if ((unsigned)a0 >= 3)
        return -1;
    p = (u8 *)cardState->accountIndex;
    return (p[8] >> a0) & 1;
}

char *saveDifficultyName(unsigned char idx)
{
    return (char *)saveDifficultyNames[cardState->saveRecords[idx]->difficulty];
}

int workingTitleSaveDifficulty(void)
{
    return cardState->workingSave->difficulty;
}

/* PERFRAME(timer): frames is a count of steps, 30 to the second, written as
   hours, minutes and seconds and held below 1000 hours. */
char *formatSaveTime(u8 saveSlot)
{
    s32 t = cardState->saveRecords[saveSlot]->frames;
    s32 i;

    if (t > 30 * 60 * 60 * 1000 - 1) {
        t = 30 * 60 * 60 * 1000 - 1;
    }
    if (t < 0) {
        t = 0;
    }
    sprintf(saveClock, "%3d:%2d:%2d", t / (30 * 60 * 60), t / (30 * 60) % 60, t / 30 % 60);
    for (i = 0; i < 12; i++) {
        if (saveClock[i] == ' ') {
            saveClock[i] = '0';
        }
    }
    return saveClock;
}

char *saveMissionName(unsigned char saveSlot)
{
    return (char *)saveMissionNames[cardState->saveRecords[saveSlot]->missionSlot];
}

extern u8 missionUnits[];
extern const char *saveUnitNames[];

char *saveUnitName(u8 a0)
{
    int i = cardState->saveRecords[a0]->missionSlot;
    return (char *)saveUnitNames[missionUnits[i]];
}

char *emptyTitleMenuText(void)
{
    return "";
}

int occupiedAccountMask(void)
{
    return cardState->accountIndex->fields.occupied;
}

int workingTitleAccountSaveMask(void) {
    return ((TitleSaveSlot *)cardState->workingAccount)->saveMask;
}

char *saveControlName(int accountSlot)
{
    return (char *)saveControlNames[(u8)cardState->accounts[accountSlot][0x464]];
}

int workingTitleAccountAudioFlagsAddress(void)
{
    return (int)cardState->workingAccount + 0x45C;
}

int workingTitleAccountVoiceVolumeAddress(void)
{
    return ((int *)cardState)[0x2F8 / 4] + 0x45D;
}

int workingTitleAccountCdVolumeAddress(void)
{
    return (int)cardState->workingAccount + 0x45E;
}

char *workingTitleAccountScreenXAddress(void)
{
    return cardState->workingAccount + 0x460;
}

void setWorkingTitleSaveDifficulty(char difficulty)
{
    cardState->workingSave->difficulty = (u8)difficulty;
}

void setWorkingTitleAccountAudioFlags(char audioFlags)
{
    cardState->workingAccount[0x45C] = audioFlags;
}

void setWorkingTitleAccountVoiceVolume(char value)
{
    cardState->workingAccount[0x45D] = value;
}

void setWorkingTitleAccountCdVolume(int volume)
{
    *(char *)((*(int *)((char *)cardState + 0x2F8)) + 0x45E) = (char)volume;
}

s32 findCurrentPlayerTitleAccount(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (((cardState->accountIndex->fields.occupied >> i) & 1) != 0
            && strcmp(cardState->accounts[i] + 8, gameDisplayState->playerName) == 0
            && ((TitleSaveSlot *)cardState->accounts[i])->saveId == gameDisplayState->menuRecordBlock.saveId) {
            return i;
        }
    }
    return -1;
}

int stepTitleCardFormat(int a0) {
    int s;
    if (requestCardPollingStop() == 0) return 0;
    s = _card_format(a0 << 4);
    resetCardPorts();
    if (s == 1) return 1;
    return -1;
}

s32 stepTitleSaveFileCreation(s32 port)
{
    s32 fd;

    if (requestCardPollingStop() == 0) {
        return 0;
    }
    fd = open(cardState->saveFilePaths[port], 0x20200);
    cardState->fileDescriptor = fd;
    if (fd == -1) {
        close(-1);
        resetCardPorts();
        return -1;
    }
    close(fd);
    resetCardPorts();
    return 1;
}

/* Group 4 uses the same page and step fields as group 3. */
short newFileDifficulty = 0;
Ovl1Handler loadCardScanSteps[] = {beginLoadCardScanWait, waitForLoadCardStatuses};
Ovl1Handler loadCardPresenceSteps[] = {checkForLoadCards, updateNoLoadCardPrompt};
Ovl1Handler loadPortSelectionSteps[] = {beginLoadPortSelection, selectLoadCardPort};
Ovl1Handler loadCardErrorSteps[] = {checkLoadCardError, updateLoadCardErrorPrompt};
Ovl1Handler loadCardFormatSteps[] = {checkLoadCardFormat, updateUnformattedCardPrompt};
Ovl1Handler missingSaveFileSteps[] = {checkForMissingSaveFile, updateMissingSaveFilePrompt};
Ovl1Handler accountListReadSteps[] = {beginAccountListRead, updateAccountListIndexRead, updateAccountListRead, updateAccountListReadError};
Ovl1Handler accountSelectionSteps[] = {beginAccountSelection, updateAccountSelection};
Ovl1Handler selectedAccountLoadSteps[] = {beginSelectedAccountLoad, applySelectedAccount, updateSelectedAccountSaveReads, waitForSaveReadErrorExit};
Ovl1Handler fileSelectionSteps[] = {initFileSelection, updateFileSelection};
Ovl1Handler newFileDifficultySteps[] = {initNewFileDifficulty, updateNewFileDifficulty};
Ovl1Handler fileDiscCheckSteps[] = {initFileDiscCheck, checkFileStageDisc, waitForFileDiscLidOpen, retryFileDiscCheck};
Ovl1Handler *secondaryMenuPages[12] = {
    loadCardScanSteps, loadCardPresenceSteps, loadPortSelectionSteps, loadCardErrorSteps,
    loadCardFormatSteps, missingSaveFileSteps, accountListReadSteps, accountSelectionSteps,
    selectedAccountLoadSteps, fileSelectionSteps, newFileDifficultySteps, fileDiscCheckSteps,
};
Ovl1Handler secondaryMenuSteps[] = {initSecondaryMenu, dispatchSecondaryMenuPage};

const char *saveMissionNames[] = {
    missionLabel0, missionLabel1, missionLabel2, missionLabel3,
    missionLabel4, missionLabel5, missionLabel6, missionLabel7,
    missionLabel8, missionLabel9, missionLabel10, missionLabel11,
    missionLabel12, missionLabel13, missionLabel14, missionLabel15,
    missionLabel16, missionLabel17, missionLabel18, missionLabel19,
    missionLabel20, missionLabel21, missionLabel22, missionLabel23,
    missionLabel24, missionLabel25, missionLabel26, missionLabel27,
    missionLabel28, missionLabel29, missionLabel30, missionLabel31,
    missionLabel32, missionLabel33, missionLabel34, missionLabel35,
    missionLabel36, missionLabel37, missionLabel38, missionLabel39,
    missionLabel40, missionLabel41, missionLabel42, missionLabel43,
    missionLabel44, missionLabel45, missionLabel46, missionLabel47,
    missionLabel48, missionLabel19, missionLabel50, missionLabel51,
    missionLabel52, missionLabel53, missionLabel54, missionLabel55,
    missionLabel56, missionLabel57, missionLabel58, missionLabel59,
    missionLabel19,
};

const char *saveUnitNames[] = {
    unitLabel0, unitLabel1, unitLabel2, unitLabel3, unitLabel4, unitLabel5,
};

u8 missionUnits[] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 5, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 3, 3, 3,
    3, 5, 2, 2, 2, 2, 1, 2, 2, 3, 3, 5, 5,
};

const char *saveDifficultyNames[] = {easyLabel, normalLabel, hardLabel, veryHardLabel};
const char *saveControlNames[] = {easyLabel, normalLabel};
