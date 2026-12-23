#include "common.h"

int spuDmaEvent = 0;   /* DMA event handle. */
unsigned int D_80194864 = 0;   /* Key-on voice mask. */
int spuRequestedTransferMode = 0;   /* Requested transfer mode before normalization. */
int D_8019486C = 0;   /* Probable reverb enable flag, paired with the resident driver. */
int D_80194870 = 0;   /* Reverb work area reserved. */
int D_80194874 = 0;   /* Reverb start in SPU address units. */
