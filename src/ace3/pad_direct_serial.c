#include "common.h"
#include "sdk_internal.h"

/* The direct port handler clears SIO0 control through this separate pointer. */
volatile PadSerial *padDirectSerialRegs = (volatile PadSerial *)0x1F801040;
