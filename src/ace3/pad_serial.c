#include "common.h"
#include "sdk_internal.h"

/* Port range, pending slot counts, IRQ and serial register bases, VSync flag. */
int D_800B46D4 = 0;
int D_800B46D8 = 1;
int D_800B46DC[2] = {-1, -1};
volatile int *D_800B46E4 = (volatile int *)0x1F801070;
volatile PadSerial *D_800B46E8 = (volatile PadSerial *)0x1F801040;
int D_800B46EC = 0;
