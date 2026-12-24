#include "common.h"
#include "sdk_internal.h"

/* StartRCnt and StopRCnt update I_MASK one word past I_STAT. */
volatile u32 *counterInterruptRegs = (volatile u32 *)0x1F801070;
RCntRegs *rootCounters = (RCntRegs *)0x1F801100;
u32 counterInterruptMasks[] = {0x10, 0x20, 0x40, 0x01};
