#include "common.h"

int spuDmaEvent = 0;   /* DMA event handle. */
unsigned int D_800B4750 = 0;   /* Key-on voice mask. */
int spuRequestedTransferMode = 0;   /* Requested transfer mode before normalization. */
int D_800B4758 = 0;   /* Reverb enabled. */
int D_800B475C = 0;   /* Reverb work area reserved. */
int D_800B4760 = 0;   /* Reverb start in SPU address units. */
