#ifndef MDEC_TABLES_H
#define MDEC_TABLES_H

#include "types.h"

typedef struct {
    u32 command;
    u32 luma[16];
    u32 chroma[16];
} MdecQuant;

typedef struct {
    u32 command;
    u32 coefficients[32];
} MdecScale;

extern MdecQuant mdecQuant;
extern MdecScale mdecScale;

#if defined(__clang__)
_Static_assert(sizeof(MdecQuant) == 132 && sizeof(MdecScale) == 132, "MDEC packet extent");
_Static_assert(__builtin_offsetof(MdecQuant, chroma) == 68, "second quantization matrix");
#endif

#endif
