#include "common.h"

/* DMA interrupt control register used by the DMA trap and setter. */
volatile unsigned int *D_80194678 = (volatile unsigned int *)0x1F8010F4;
