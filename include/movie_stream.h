#ifndef MOVIE_STREAM_H
#define MOVIE_STREAM_H

#include "types.h"

/* Both paths reserve the same stream state before the aligned payload. */
typedef struct {
    u8 kind;
    s16 startTick, endTick;
    s16 params[4];
} MovieStreamEntry;

typedef struct MovieStreamState {
    u8 pendingTransition, entriesActive;
    s32 pictureTicks;
    s16 pictureIndex;
    u8 effectKind;
    s32 effectTicks;
    u8 entryIndex;
    MovieStreamEntry entries[2][5];
    u8 writeBank, displayBank, stopRequested, streamMode;
    u8 tileClutFlags[2][20];
    s32 streamId, ringBytes, ringAddress;
} MovieStreamState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MovieStreamEntry) == 14, "stream entry stride");
_Static_assert(__builtin_offsetof(MovieStreamState, entries) == 0x12, "stream entries");
_Static_assert(__builtin_offsetof(MovieStreamState, stopRequested) == 0xA0, "movie stop flag");
_Static_assert(__builtin_offsetof(MovieStreamState, tileClutFlags) == 0xA2, "stream banks");
_Static_assert(__builtin_offsetof(MovieStreamState, streamId) == 0xCC &&
               __builtin_offsetof(MovieStreamState, ringBytes) == 0xD0 &&
               __builtin_offsetof(MovieStreamState, ringAddress) == 0xD4, "movie request");
_Static_assert(sizeof(MovieStreamState) == 0xD8, "stream state");
#endif

#endif
