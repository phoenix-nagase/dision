#include "common.h"
#include "sdk_internal.h"

/* Port range, pending slot counts, IRQ and serial register bases, VSync flag. */
int padFirstPort = 0;
int padLastPort = 1;
int padPendingSlots[2] = {-1, -1};
volatile int *padInterruptRegs = (volatile int *)0x1F801070;
volatile PadSerial *padSerialRegs = (volatile PadSerial *)0x1F801040;
int padVsyncPending = 0;
