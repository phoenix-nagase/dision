#include "common.h"
#include "ace3/structs.h"

extern short padDevice8Modes[3];
extern short padDevice9Modes[3];

PadModeRecord padModeRecords[2] = {
    {8, padDevice8Modes},
    {9, padDevice9Modes},
};

PadMotorRecord padMotorRecords[3] = {
    {1, {1, 2, 0}},
    {2, {1, 1, 1}},
    {4, {4, 3, 1}},
};

GamePadState gamePad;
PadMainModeEntry padMainModeMap[2] = {{8, 1, 2}, {9, 0, 3}};
u8 residentStartupCopySource[8] = {0, 0, 0, 0, 0, 4, 0, 2};
GamePadState *gamePadState = &gamePad;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(padModeRecords) == 16, "pad mode records");
_Static_assert(__builtin_offsetof(PadModeRecord, modes) == 4, "pad mode list");
_Static_assert(sizeof(padMotorRecords) == 12, "pad motor records");
_Static_assert(__builtin_offsetof(PadMotorRecord, actuator) == 1, "actuator triple");
_Static_assert(sizeof(GamePadSlot) == 16, "pad slot stride");
_Static_assert(__builtin_offsetof(GamePadState, slots) == 0x44, "direct buffers");
_Static_assert(__builtin_offsetof(GamePadState, mode) == 0xCC, "pad mode");
_Static_assert(sizeof(GamePadState) == 0xD0, "pad state extent");
#endif
