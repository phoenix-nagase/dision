#ifndef ACE3_STRUCTS_H
#define ACE3_STRUCTS_H

/* Structures of the game program (ACE3.BIN in jpn1) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct { char pad0[0xE20]; s32 fE20; } Unk800BCB98;

typedef struct { u8 f0; u8 f1; s16 f2; s32 f4; } Unk800BCFD8;

typedef struct {
    char pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    char pad170[4];
    s32 f174;
    char pad178[4];
    u32 f17C;
    u32 f180;
} Unk800BCBBC;

typedef struct {
    s32 f0;
    char pad4[0x14];
    u32 f18;
    char pad1C[0x24];
    s32 f40;
} Unk800BCBAC;

typedef struct { char pad0[8]; s32 f8; } Unk800BCBE0;

typedef struct { char pad0[8]; s32 f8; } Unk800BCD8C;

typedef struct { char pad0[0x1548]; s32 f1548; } Unk800BD080;

typedef struct { s32 f0; u8 f4; u8 f5; u16 f6; char f8[0x40]; s16 f48; } Unk800BCE4C;

typedef struct { Unk800BCE4C *f0; } Unk800BCE5C;

typedef struct { char pad[0x38]; } Unk800B3B94;

typedef struct { char pad[0x14]; } Unk800B3E6C;

typedef struct { char pad[0x10]; } Unk800B3EBC;

typedef struct { u8 f0; u8 f1; u16 f2; u8 f4; u8 f5; u8 f6; u8 f7; void *f8; s32 fC; } Unk80067380;

typedef struct { char pad0[0xC4]; s32 fC4; s32 fC8; } Unk800BCE54_28;

typedef struct { char pad0[0x28]; Unk800BCE54_28 *f28; } Unk800BCE54;

#endif /* ACE3_STRUCTS_H */
