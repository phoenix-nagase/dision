#include "common.h"
#include "sdk_internal.h"

struct SpuReverbState spuReverbState = {0};
volatile unsigned int spuPendingKeys = 0;
volatile int spuRequestMask = 0;
