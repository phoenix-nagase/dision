#include "sound_tick.h"

void SsSeqCalledTbyT(void);

/* Callback slots hold the sequence tick and the previous interrupt handler. */
TickMode soundTickMode = {60, 1, {SsSeqCalledTbyT, 0}, {0, 0, 0x7F, 0}};

/* The half-rate handler runs the sequence on every second call. */
int soundTickPhase = 0;
