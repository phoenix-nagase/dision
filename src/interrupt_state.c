#include "common.h"
#include "sdk_internal.h"

/* The interrupt stack and saved state are present in the loaded image. */
IntrEnv intrEnv = {0};
