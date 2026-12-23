#include "common.h"
#include "gpu_environment.h"
#include "psyq/stdio.h"

/* SYS keeps the active driver and diagnostic routine before the environment. */
extern GpuDriver D_800BB91C;
GpuDriver *D_800BB95C = &D_800BB91C;
int (*D_800BB960)(const char *, ...) = printf;

GpuEnv gpuEnv = {0};

/* ResetGraph indexes by GPU type, reading the low half of each word. */
unsigned int gpuTypeWidths[3] = {1024, 1024, 1024};
unsigned int gpuTypeHeights[3] = {512, 512, 1024};
