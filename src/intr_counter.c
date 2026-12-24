#include "common.h"

/* The interrupt trap compares the pre-increment count with 0x801. */
int interruptTimeoutCount = 0;
