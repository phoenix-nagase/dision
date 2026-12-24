#include "common.h"
#include "sdk_internal.h"

/* Remaining reply bytes, SIO0 registers and initial callback result. */
int padReplyBytesLeft = 0;
volatile PadSerial *padReplySerialRegs = (volatile PadSerial *)0x1F801040;
int padPrepareResult = 0;
int padMultiReply = 0; /* Multitap reply in progress. */
