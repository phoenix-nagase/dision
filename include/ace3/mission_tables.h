#ifndef ACE3_MISSION_TABLES_H
#define ACE3_MISSION_TABLES_H

#include "ace3/structs.h"

typedef struct {
    u16 x, y;
    const u8 *text;
} MessageLine;

typedef struct {
    u8 flags, holdTicks;
    s16 clutOffset;
    s32 lineCount;
    MessageLine lines[2];
    s32 selector;
} DisplayMessage;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MessageLine) == 8, "message line");
_Static_assert(sizeof(DisplayMessage) == 28, "display message");
_Static_assert(__builtin_offsetof(DisplayMessage, selector) == 24, "message selector");
#endif

extern u8 panelCueSlots[];
extern u8 missionCueSelectors[];
extern u8 panelCueIds[];
extern s32 panelCueMasks[];
extern u8 panelCueLabels[];
extern VECTOR groupOffsets[];
extern u8 groupOffsetIndices[][8];
extern u16 groupRolls[];
extern u8 groupRollIndices[][8];
extern u8 messageGlyphRects[][4];
extern u8 messageStreamCommands[][12];
#if defined(REGION_JPN) || defined(REGION_USA)
#define DISPLAY_MESSAGE_COUNT 54
#else
#define DISPLAY_MESSAGE_COUNT 52
#endif
extern DisplayMessage displayMessages[DISPLAY_MESSAGE_COUNT];
extern u8 objectEventMasks[];

#endif
