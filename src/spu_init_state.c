#include "common.h"

int spuEnvironment = 0;   /* Bit 0 selects buffered voice updates. */
int spuStarted = 0;   /* Set by SpuStart and cleared by SpuQuit. */
