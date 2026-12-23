#include "common.h"
#include "sdk_internal.h"

/* StartRCnt and StopRCnt update I_MASK one word past I_STAT. */
volatile u32 *D_800BCB14 = (volatile u32 *)0x1F801070;
RCntRegs *D_800BCB18 = (RCntRegs *)0x1F801100;
u32 D_800BCB1C[] = {0x10, 0x20, 0x40, 0x01};
