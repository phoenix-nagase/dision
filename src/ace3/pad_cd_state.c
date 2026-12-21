#include "common.h"
#include "ace3/structs.h"

extern PadEffect padEffects[6];
extern Unk800BCBB0 streamChannels;
Unk800BCBA8 cdDriveState;
Unk800BCBAC cdReadRequest;

PadEffect *padEffectSlots = padEffects;
Unk800BCBA8 *D_800BCBA8 = &cdDriveState;
Unk800BCBAC *D_800BCBAC = &cdReadRequest;
Unk800BCBB0 *D_800BCBB0 = &streamChannels;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PadEffect) == 4, "pad effect stride");
_Static_assert(sizeof(cdDriveState) == 0x30, "drive state extent");
_Static_assert(__builtin_offsetof(Unk800BCBA8, result) == 0x28, "drive status words");
_Static_assert(sizeof(cdReadRequest) == 0x50, "request extent");
_Static_assert(__builtin_offsetof(Unk800BCBAC, f8) == 8, "read completion callback");
_Static_assert(__builtin_offsetof(Unk800BCBAC, f44) == 0x44, "start tick");
#endif
