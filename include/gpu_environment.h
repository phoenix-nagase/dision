#ifndef GPU_ENVIRONMENT_H
#define GPU_ENVIRONMENT_H

#include "sdk_internal.h"

extern GpuDriver gpuDriverTable;
extern GpuDriver *gpuActiveDriver;
extern GpuEnv gpuEnv;
extern unsigned int gpuTypeWidths[3];
extern unsigned int gpuTypeHeights[3];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(GpuDriver) == 0x40, "GPU driver table");
_Static_assert(__builtin_offsetof(GpuDriver, addque2) == 0x08, "queue submission");
_Static_assert(__builtin_offsetof(GpuDriver, exeque) == 0x24, "queue executor");
_Static_assert(__builtin_offsetof(GpuDriver, reset) == 0x34, "GPU reset");
_Static_assert(sizeof(GpuEnv) == 0x80, "GPU environment");
_Static_assert(__builtin_offsetof(GpuEnv, w) == 4, "GPU width");
_Static_assert(__builtin_offsetof(GpuEnv, h) == 6, "GPU height");
_Static_assert(__builtin_offsetof(GpuEnv, drawsync_cb) == 0xC, "draw-sync callback");
_Static_assert(__builtin_offsetof(GpuEnv, drawenv) == 0x10, "current draw environment");
_Static_assert(__builtin_offsetof(GpuEnv, dispenv) == 0x6C, "current display environment");
#endif

#endif
