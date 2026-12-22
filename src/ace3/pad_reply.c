#include "common.h"
#include "sdk_internal.h"

/* Remaining reply bytes, SIO0 registers and initial callback result. */
int D_800B46FC = 0;
volatile PadSerial *D_800B4700 = (volatile PadSerial *)0x1F801040;
int D_800B4704 = 0;
int D_800B4708 = 0; /* Multitap reply in progress. */
