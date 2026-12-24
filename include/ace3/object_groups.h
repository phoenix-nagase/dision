#ifndef ACE3_OBJECT_GROUPS_H
#define ACE3_OBJECT_GROUPS_H

#include "types.h"
#include "psyq/libgte.h"

/* GroupState and ObjectGroupDef are indexed by the same group number. */
typedef struct { s32 flags; u16 memberCount; u8 leaderSlot; u8 breakawayMode; s32 modeTicks; } GroupState;
typedef struct { char pad0[2]; u16 memberCount; u8 memberSlots[8]; } ObjectGroupDef;

typedef struct { s16 present; u8 column; u8 row; s16 initialModel; s16 replacementModel; } TerrainTileChange;
typedef struct { u16 linkType; u8 sourceSlot; u8 destinationSlot; VECTOR offset; } ObjectLinkDef;

#endif
