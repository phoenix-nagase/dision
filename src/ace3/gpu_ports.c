#include "gpu_ports.h"

volatile unsigned int *gpuGp0 = (volatile unsigned int *)0x1F801810;
volatile unsigned int *gpuGp1 = (volatile unsigned int *)0x1F801814;
volatile unsigned int *gpuDmaAddress = (volatile unsigned int *)0x1F8010A0;
volatile unsigned int *gpuDmaBlock = (volatile unsigned int *)0x1F8010A4;
volatile unsigned int *gpuDmaControl = (volatile unsigned int *)0x1F8010A8;
volatile unsigned int *gpuOtcAddress = (volatile unsigned int *)0x1F8010E0;
volatile unsigned int *gpuOtcBlock = (volatile unsigned int *)0x1F8010E4;
volatile unsigned int *gpuOtcControl = (volatile unsigned int *)0x1F8010E8;
volatile unsigned int *gpuDmaPriority = (volatile unsigned int *)0x1F8010F0;

volatile int gpuQueueIn = 0;
volatile int gpuQueueOut = 0;

int gpuAddMask = 0;
int gpuExecMask = 0;
int gpuResetMask = 0;

int gpuDeadline = 0;
int gpuPollCount = 0;
