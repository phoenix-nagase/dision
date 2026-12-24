#ifndef ACE3_OBJECT_GROUPS_H
#define ACE3_OBJECT_GROUPS_H

#include "types.h"
#include "psyq/libgte.h"

/* GroupState and ObjectGroupDef are indexed by the same group number. */
typedef struct { s32 f0; u16 f4; u8 f6; u8 f7; s32 f8; } GroupState;
typedef struct { char pad0[2]; u16 f2; u8 f4[8]; } ObjectGroupDef;

typedef struct { s16 f0; u8 f2; u8 f3; s16 f4; s16 f6; } Unk800BCEE0;
typedef struct { u16 f0; u8 f2; u8 f3; VECTOR offset; } ObjectLinkDef;

#endif
