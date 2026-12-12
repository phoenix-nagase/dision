#ifndef ACE3_STRUCTS_H
#define ACE3_STRUCTS_H

/* Structures of the game program (ACE3.BIN in jpn1) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct { char pad0[0xE20]; s32 fE20; } Unk800BCB98;

typedef struct { u8 f0; u8 f1; s16 f2; s32 f4; } Unk800BCFD8;

typedef struct { char pad0[0x17C]; u32 f17C; u32 f180; } Unk800BCBBC;

#endif /* ACE3_STRUCTS_H */
