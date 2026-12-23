#include "common.h"

/* The DMA trap reads each channel's MADR at a 16-byte stride. */
volatile int *intrMadr = (volatile int *)0x1F801080;
