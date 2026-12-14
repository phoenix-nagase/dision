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

#endif /* OVL1_STRUCTS_H */
