#include "common.h"
#include "ace3/structs.h"
#include "psyq/libcd.h"

extern PadEffect padEffects[6];
extern StreamChannels streamChannels;

/* Parallel to cdArchiveNames: game and stream indices, then their data files. */
CdlLOC cdArchiveLocations[4];
u_long cdArchiveSizes[4];
CdDriveState cdDriveState;
CdReadRequest cdReadRequest;

PadEffect *padEffectSlots = padEffects;
CdDriveState *cdDriveStatePtr = &cdDriveState;
CdReadRequest *cdReadRequestPtr = &cdReadRequest;
StreamChannels *streamChannelsPtr = &streamChannels;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PadEffect) == 4, "pad effect stride");
_Static_assert(sizeof(cdArchiveLocations) == 0x10, "archive locations");
_Static_assert(sizeof(cdArchiveSizes) == 0x10, "archive byte sizes");
_Static_assert(sizeof(cdDriveState) == 0x30, "drive state extent");
_Static_assert(__builtin_offsetof(CdDriveState, gameBaseSector) == 0x10, "game data sector");
_Static_assert(__builtin_offsetof(CdDriveState, streamBaseSector) == 0x14, "stream data sector");
_Static_assert(__builtin_offsetof(CdDriveState, result) == 0x28, "drive status words");
_Static_assert(sizeof(cdReadRequest) == 0x50, "request extent");
_Static_assert(__builtin_offsetof(CdReadRequest, complete) == 8, "read completion callback");
_Static_assert(__builtin_offsetof(CdReadRequest, lastSectorTick) == 0x44, "start tick");
#endif
