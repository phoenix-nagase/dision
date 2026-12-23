#include "common.h"

/* DMA interrupt control register used by the DMA trap and setter. */
volatile unsigned int *D_800B6184 = (volatile unsigned int *)0x1F8010F4;
