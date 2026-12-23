#include "common.h"
#include "sdk_internal.h"

/* Transfer completion, port reset, next transmit byte and port or slot preparation. */
void (*D_80194EA8)(int) = 0;
void (*D_80194EAC)(void *) = 0;
int (*D_80194EB0)(PadPort *, int) = 0;
void (*D_80194EB4)(PadPort *) = 0;
