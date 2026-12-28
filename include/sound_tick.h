#ifndef SOUND_TICK_H
#define SOUND_TICK_H

#include "psyq/libetc.h"

typedef struct {
    s8 vsync, halfRate, interrupt;
    u8 pad;
} TickFlags;

/* The startup routine addresses the callbacks and flags from one base. */
typedef struct {
    int mode, external;
    InterruptHandler callbacks[2];
    TickFlags flags;
} TickMode;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(TickMode, callbacks) == 8, "tick callbacks");
_Static_assert(__builtin_offsetof(TickMode, flags) == 16, "tick flags");
_Static_assert(sizeof(TickMode) == 20, "tick state");
#endif

extern TickMode soundTickMode;
extern int soundTickPhase;

#endif
