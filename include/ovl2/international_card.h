#ifndef INTERNATIONAL_MENU_CARD_H
#define INTERNATIONAL_MENU_CARD_H

#include "types.h"

/* The menu owns a larger block. These fields are relative to the
 * polling flag, with different-sized prefixes on the two discs. */
#ifdef REGION_EUR
#define MENU_POLL_OFFSET 0x121C
#else
#define MENU_POLL_OFFSET 0x131C
#endif

typedef struct {
    char prefix[MENU_POLL_OFFSET];
    int pollingEnabled;
    char pad04[4];
    s16 loadResult[2];
    char pad0C[4];
    int fileDescriptor;
    u16 freeBlocks[2];
    u16 directoryEntryCount[2];
    char directoryNames[2][15][20];
    char saveFilePaths[2][26];
    char padAfterPaths[4];
    u8 statusReady[2], fileOpenSucceeded[2];
    u8 pollStep[2];
    char padSteps[2];
    u8 pollRetryCount[2];
    char padRetry[2];
    int pollingPort;
} MenuSaveState;
extern MenuSaveState *menuSaveState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(MenuSaveState, freeBlocks) == MENU_POLL_OFFSET + 0x14, "block counts");
_Static_assert(__builtin_offsetof(MenuSaveState, saveFilePaths) == MENU_POLL_OFFSET + 0x274, "card paths");
_Static_assert(__builtin_offsetof(MenuSaveState, pollingPort) == MENU_POLL_OFFSET + 0x2B8, "polling port");
#endif

#endif
