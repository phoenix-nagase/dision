#include "common.h"
#include "sdk_internal.h"

/* Remaining reply bytes, SIO0 registers and initial callback result. */
int D_80194F20 = 0;
volatile PadSerial *D_80194F24 = (volatile PadSerial *)0x1F801040;
int D_80194F28 = 0;
