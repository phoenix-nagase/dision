#include "common.h"
#include "sdk_internal.h"

/* Port range, pending slot counts, IRQ and serial register bases, VSync flag. */
int D_80194EF8 = 0;
int D_80194EFC = 1;
int D_80194F00[2] = {-1, -1};
volatile int *D_80194F08 = (volatile int *)0x1F801070;
volatile PadSerial *D_80194F0C = (volatile PadSerial *)0x1F801040;
int D_80194F10 = 0;
