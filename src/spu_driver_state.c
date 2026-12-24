#include "common.h"

int spuDmaEvent = 0;   /* DMA event handle. */
unsigned int spuKeyOnMask = 0;   /* Key-on voice mask. */
int spuRequestedTransferMode = 0;   /* Requested transfer mode before normalization. */
int spuReverbEnabled = 0;   /* Probable reverb enable flag, paired with the resident driver. */
int spuReverbReserved = 0;   /* Reverb work area reserved. */
int spuReverbStartUnits = 0;   /* Reverb start in SPU address units. */
