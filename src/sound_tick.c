#include "sound_tick.h"

void SsSeqCalledTbyT(void);

TickMode soundTickMode = {60, 1};

/* Sequence tick, then the previous interrupt handler if one was installed. */
InterruptHandler soundTickCallbacks[2] = {SsSeqCalledTbyT, 0};

TickFlags soundTickFlags = {0, 0, 0x7F, 0};

/* The half-rate handler runs the sequence on every second call. */
int soundTickPhase = 0;
