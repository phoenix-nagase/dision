#ifndef OVL1_STRUCTS_H
#define OVL1_STRUCTS_H

/* Structures of overlay 1 (ACE.BPB entry 1) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct { char pad0[8]; s32 f8; } Unk800DD910;

typedef struct { char pad0[0x20]; s32 f20; } Unk800BCE60;

#endif /* OVL1_STRUCTS_H */
