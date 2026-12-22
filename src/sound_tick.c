#include "psyq/libetc.h"

void SsSeqCalledTbyT(void);

/* Sequence tick, then the previous interrupt handler if one was installed. */
InterruptHandler soundTickCallbacks[2] = {SsSeqCalledTbyT, 0};
