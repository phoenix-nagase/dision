#include "common.h"

/* _spu_init clears ten halfwords. SpuSetKey uses the first four. */
volatile u16 spuRequests[10];
