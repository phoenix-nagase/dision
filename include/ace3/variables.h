#ifndef ACE3_VARIABLES_H
#define ACE3_VARIABLES_H

/* Globals of the game program (ACE3.BIN in jpn1), by address. */

#include "structs.h"

Unk800BCE4C **D_800BCE4C;
Unk800BCE54 *D_800BCE54;
Unk800BCE4C **D_800BCE5C;
Unk800BCE60 *D_800BCE60;
Unk800BCEC0 *D_800BCEC0;
Unk800BCEF8 *D_800BCEF8;
s32 D_800BCEA8;
extern struct { char pad[3]; unsigned char b; char pad2[16]; } D_800C5830[];
extern struct { unsigned char f0; unsigned char pad; short f2; } D_800C6550[];
extern struct { int pad0; short f4; short f6; unsigned char f8; unsigned char f9; unsigned char fA; } D_800C7190;
extern Unk800C6A60 D_800C6A60[];
extern Unk800C6D60 D_800C6D60;
extern s32 D_800C6FD0[];
extern Unk800C6ED0 *D_800C6ED0[];
extern Unk800B1FC4 D_800B1FC4[];

#endif /* ACE3_VARIABLES_H */
