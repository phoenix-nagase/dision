#ifndef MOVIE_STREAM_H
#define MOVIE_STREAM_H

#include "types.h"

/* Both paths reserve the same stream state before the aligned payload. */
typedef struct {
    u8 f0;
    s16 f2, f4;
    s16 f6[4];
} Unk800BD054_12;

typedef struct S_800BD054 {
    u8 f0, f1;
    s32 f4;
    s16 f8;
    u8 fA;
    s32 fC;
    u8 f10;
    Unk800BD054_12 f12[2][5];
    u8 f9E, f9F, fA0, fA1;
    u8 fA2[2][20];
    s32 fCC, fD0, fD4;
} Unk800BD054;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Unk800BD054_12) == 14, "stream entry stride");
_Static_assert(__builtin_offsetof(Unk800BD054, f12) == 0x12, "stream entries");
_Static_assert(__builtin_offsetof(Unk800BD054, fA0) == 0xA0, "movie stop flag");
_Static_assert(__builtin_offsetof(Unk800BD054, fA2) == 0xA2, "stream banks");
_Static_assert(__builtin_offsetof(Unk800BD054, fCC) == 0xCC &&
               __builtin_offsetof(Unk800BD054, fD0) == 0xD0 &&
               __builtin_offsetof(Unk800BD054, fD4) == 0xD4, "movie request");
_Static_assert(sizeof(Unk800BD054) == 0xD8, "stream state");
#endif

#endif
