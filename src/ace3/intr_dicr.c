#include "common.h"

/* DMA interrupt control register used by the DMA trap and setter. */
volatile unsigned int *dicrReg = (volatile unsigned int *)0x1F8010F4;
