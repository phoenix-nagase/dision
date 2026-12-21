#ifndef ACE3_VARIABLES_H
#define ACE3_VARIABLES_H

/* Globals of the game program (ACE3.BIN in jpn1), by address. */

#include "structs.h"

extern ChannelMap slotChannels;
extern TrackedSlot trackedSlots[4];
extern Unk80071770 leadPoseHistory[64];
extern u8 leadPoseFlags[64];
extern FlightAudio flightAudio;

/* One full turn and one unit of amplitude both use 0x4000. */
extern const s16 angleSinTable[];
extern const s16 angleAtanTable[];
extern const s16 angleAsinTable[];

extern s16 D_800B6DD4[];
/* Packed trigonometric table. The second label starts at the high halfword. */
extern u16 anglePairs[];
extern s16 anglePairCos[];

Unk800BCE4C **D_800BCE4C;
Unk800BCE54 *D_800BCE54;
Unk800BCE4C **D_800BCE5C;
Unk800BCE60 *D_800BCE60;
Unk800BCEC0 *D_800BCEC0;
Unk800BCEF8 *D_800BCEF8;
s32 D_800BCEA8;
extern GameVoice gameVoices[24];
extern SoundTimer soundTimers[8];
extern struct { u32 flags; short f4; short f6; unsigned char f8; unsigned char f9; unsigned char fA; } D_800C7190;
extern Unk800C67A0 *D_800C67A0[64];
extern Unk800C68E0 D_800C68E0[32];
extern Unk800C6A60 D_800C6A60[64];
extern Unk800C6D60 D_800C6D60;
extern Unk800C6D80 objectLinks[64];
extern u8 objectCountdowns[64];
extern s32 D_800C6FD0[64];
extern Unk800C6ED0 *D_800C6ED0[64];
extern Unk800B1FC4 D_800B1FC4[];

#endif /* ACE3_VARIABLES_H */
