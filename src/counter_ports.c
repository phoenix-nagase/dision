#include "common.h"
#include "sdk_internal.h"

/* StartRCnt and StopRCnt update I_MASK one word past I_STAT. */
volatile u32 *D_80194718 = (volatile u32 *)0x1F801070;
RCntRegs *D_8019471C = (RCntRegs *)0x1F801100;
u32 D_80194720[] = {0x10, 0x20, 0x40, 0x01};
