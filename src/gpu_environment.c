#include "common.h"
#include "gpu_environment.h"

GpuEnv gpuEnv = {0};

/* ResetGraph indexes by GPU type, reading the low half of each word. */
unsigned int gpuTypeWidths[3] = {1024, 1024, 1024};
unsigned int gpuTypeHeights[3] = {512, 512, 1024};
