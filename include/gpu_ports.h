#ifndef GPU_PORTS_H
#define GPU_PORTS_H

extern volatile unsigned int *gpuGp0;
extern volatile unsigned int *gpuGp1;
extern volatile unsigned int *gpuDmaAddress;
extern volatile unsigned int *gpuDmaBlock;
extern volatile unsigned int *gpuDmaControl;
extern volatile unsigned int *gpuOtcAddress;
extern volatile unsigned int *gpuOtcBlock;
extern volatile unsigned int *gpuOtcControl;
extern volatile unsigned int *gpuDmaPriority;

extern unsigned char gpuControlBytes[256];
extern volatile int gpuQueueIn;
extern volatile int gpuQueueOut;

extern int gpuAddMask;
extern int gpuExecMask;
extern int gpuResetMask;

extern int gpuDeadline;
extern int gpuPollCount;

#endif
