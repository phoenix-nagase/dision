#ifndef ACE3_ULZ_H
#define ACE3_ULZ_H

#include "types.h"

/* Incremental decoder state after initialization. Address words are PS1
 * addresses. The single-call decoder does not touch this storage. */
typedef struct {
    u32 nextFlagWord;
    u32 nextLiteral;
    u32 nextMatch;
    u32 flags;
    s32 flagBitsLeft;
    s32 bytesLeft;
    s32 distanceBits; /* Negative after clearing the context. */
    u32 distanceMask;
    u32 outputCursor;
    s32 byteBudget;
    s32 finalStep;
    s32 plannedBytes;
} UlzStepContext;

extern UlzStepContext ulzStepContext;

#endif
