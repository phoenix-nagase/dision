#ifndef OVL1_STRUCTS_H
#define OVL1_STRUCTS_H

/* Structures of overlay 1 (ACE.BPB entry 1) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct { char pad0[8]; s32 f8; } Unk800DD910;

typedef struct {
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r, g, b, semi;
} Quad;

typedef struct { char pad0[0x24]; s32 f24; } Unk800DD9DC;

typedef struct { char pad0[0x48]; s32 f48; } Unk800DD9D0;

typedef struct {
    char pad0[0x2C];
    s16 f2C[2];
    s16 f30[2];
    char pad34[0x314];
    u8 f348[2];
    u8 f34A[2];
} Unk800DDA48;

#endif /* OVL1_STRUCTS_H */
