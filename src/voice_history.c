#include "common.h"

/* _SsVmFlush advances zeroEnvelopeIndex modulo 16 and sets a bit for
 * each voice with a zero envelope. It intersects only slots 0 through
 * 14 for release. _SsVmDoAllocate clears the voice bit in all 16. */
u32 zeroEnvelopeHistory[16];
