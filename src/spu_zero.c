#include "common.h"

/* SpuWrite0 and SpuClearReverbWorkArea transfer at most 1 KiB per pass. */
u_long spuZeroBlock[1024 / sizeof(u_long)] = {0};
