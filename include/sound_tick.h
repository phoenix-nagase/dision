#ifndef SOUND_TICK_H
#define SOUND_TICK_H

#include "psyq/libetc.h"

typedef struct {
    int mode;
    int external;
} TickMode;

typedef struct {
    s8 vsync, halfRate, interrupt;
    u8 pad;
} TickFlags;

extern TickMode soundTickMode;
extern InterruptHandler soundTickCallbacks[2];
extern TickFlags soundTickFlags;
extern int soundTickPhase;

#endif
