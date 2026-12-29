#ifndef INTERNATIONAL_MENU_CARD_H
#define INTERNATIONAL_MENU_CARD_H

#include "types.h"
#include "../structs.h"

/* The menu owns a larger block. These fields are relative to the
 * polling flag, with different-sized prefixes on the two discs. */
#ifdef REGION_EUR
#define MENU_POLL_OFFSET 0x121C
#else
#define MENU_POLL_OFFSET 0x131C
#endif

typedef struct {
    u16 buttons[20];
    PadOptions options;
    int flags;
} MenuSavedProfile;

typedef struct {
    int checksum, flags, saveId;
    u32 languageId;
    s16 selectedSaveSlot;
    u8 stageOptionBits[2], stageEntryBits[8];
    u16 bestFrames[4][60];
    u8 packedRanks[4][30];
    u32 savedMissionFrames, totalDebriefEvents, menuCrashTotal;
    MenuSavedProfile profiles[6];
    u8 audioFlags, voiceVolume, cdVolume, pad41B;
    s16 screenX, screenY;
    int optionBits;
} MenuSaveAccount;

typedef struct {
    int checksum, flags;
    u16 lastFrames[60];
    u8 packedLastRank[30];
    u8 lastDebriefEventCount[60], missionCrashes[60];
    u8 stageEntryBits[8];
    u8 stageEntryId, gunId, primaryWeaponId, alternateWeaponId;
    char pad122[2];
    int frames;
    u8 difficulty, missionSlot;
    char pad12A[2];
} MenuSaveSlot;

typedef struct {
    CardHeader header;
    MenuSaveAccount account;
    MenuSaveSlot slots[6];
    MenuSaveAccount backupAccount;
    MenuSaveSlot backupSlot;
    int events[7];
    char padBeforePolling[4];
    int pollingEnabled;
    s16 infoOrClearResult[2];
    s16 loadResult[2];
    char pad0C[4];
    int fileDescriptor;
    u16 freeBlocks[2];
    u16 directoryEntryCount[2];
    char directoryNames[2][15][20];
    char saveFilePaths[2][26];
    int infoPollCountdown;
    u8 statusReady[2], fileOpenSucceeded[2];
    u8 pollStep[2];
    u8 pollEventResult[2];
    u8 pollRetryCount[2];
    char padRetry[2];
    int pollingPort;
    int portState[2];
    s16 transferRetries, f2C6, f2C8;
} MenuSaveState;
extern MenuSaveState *menuSaveState;

/* International view at GameDisplayState + 0x960. The last-rank row
 * supplies the mission ranks used by the resident script branches. */
typedef struct {
    u8 f0, selectedSaveSlot, pictureListIndex, pad03[9];
    int saveId, menuModeFlags, flags;
    u8 stageEntryFlags[64], slotEntryFlags[64], stageOptionFlags[16];
    u16 bestFrames[4][60], lastFrames[60];
    u8 bestRank[4][60], lastRank[60];
    int lastDebriefEventCount[60], missionCrashes[60];
    int totalMissionFrames;
    u32 totalDebriefEvents, menuCrashTotal, savedMissionFrames;
} MenuRecords;

#define MENU_RECORDS ((MenuRecords *)(gameDisplayState + 0x960))

#if defined(__clang__) && defined(__mips__)
_Static_assert(0x960 + __builtin_offsetof(MenuRecords, lastRank) ==
               __builtin_offsetof(GameDisplayState, missionRanks), "mission rank row");
_Static_assert(0x960 + __builtin_offsetof(MenuRecords, missionCrashes) ==
               __builtin_offsetof(GameDisplayState, missionCrashes), "mission crash row");
_Static_assert(0x960 + __builtin_offsetof(MenuRecords, totalDebriefEvents) ==
               __builtin_offsetof(GameDisplayState, totalDebriefEvents), "total debrief events");
_Static_assert(0x960 + __builtin_offsetof(MenuRecords, savedMissionFrames) ==
               __builtin_offsetof(GameDisplayState, savedMissionFrames), "saved mission frames");
_Static_assert(0x960 + __builtin_offsetof(MenuRecords, menuCrashTotal) ==
               __builtin_offsetof(GameDisplayState, menuCrashTotal), "accumulated crashes");
_Static_assert(sizeof(MenuRecords) == 0x61C, "International menu records");
_Static_assert(__builtin_offsetof(MenuSaveState, events) == MENU_POLL_OFFSET - 0x20, "transfer size");
_Static_assert(sizeof(MenuSaveAccount) == 0x424, "card account");
_Static_assert(sizeof(MenuSaveSlot) == 0x12C, "save slot");
_Static_assert(__builtin_offsetof(MenuSaveState, pollingEnabled) == MENU_POLL_OFFSET, "polling flag");
_Static_assert(__builtin_offsetof(MenuSaveState, freeBlocks) == MENU_POLL_OFFSET + 0x14, "block counts");
_Static_assert(__builtin_offsetof(MenuSaveState, saveFilePaths) == MENU_POLL_OFFSET + 0x274, "card paths");
_Static_assert(__builtin_offsetof(MenuSaveState, pollingPort) == MENU_POLL_OFFSET + 0x2B8, "polling port");
#endif

#endif
