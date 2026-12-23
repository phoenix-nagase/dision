#include "common.h"
#include "ace3/structs.h"

extern short D_800BCB88[3];
extern short D_800BCB90[3];

PadModeRecord padModeRecords[2] = {
    {8, D_800BCB88},
    {9, D_800BCB90},
};

PadMotorRecord padMotorRecords[3] = {
    {1, {1, 2, 0}},
    {2, {1, 1, 1}},
    {4, {4, 3, 1}},
};

Unk800BCB84 gamePad;
Unk800BCB84_C8 D_800BCB74[2] = {{8, 1, 2}, {9, 0, 3}};
u8 D_800BCB7C[8] = {0, 0, 0, 0, 0, 4, 0, 2};
Unk800BCB84 *D_800BCB84 = &gamePad;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(padModeRecords) == 16, "pad mode records");
_Static_assert(__builtin_offsetof(PadModeRecord, modes) == 4, "pad mode list");
_Static_assert(sizeof(padMotorRecords) == 12, "pad motor records");
_Static_assert(__builtin_offsetof(PadMotorRecord, actuator) == 1, "actuator triple");
_Static_assert(sizeof(GamePadSlot) == 16, "pad slot stride");
_Static_assert(__builtin_offsetof(Unk800BCB84, slots) == 0x44, "direct buffers");
_Static_assert(__builtin_offsetof(Unk800BCB84, mode) == 0xCC, "pad mode");
_Static_assert(sizeof(Unk800BCB84) == 0xD0, "pad state extent");
#endif
