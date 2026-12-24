#include "common.h"
#include "sdk_internal.h"

/* Transfer completion, port reset, next transmit byte and port or slot preparation. */
void (*padSerialResultHook)(int) = 0;
void (*padPortResetHook)(void *) = 0;
int (*padTransmitByteHook)(PadPort *, int) = 0;
void (*padPrepareDataHook)(PadPort *) = 0;
