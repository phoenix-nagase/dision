#include "common.h"
#include "sdk_internal.h"

/* Driver callbacks followed by the active port array and polling state. */
void (*padSerialResultHook)(int) = 0;
void (*padPortResetHook)(void *) = 0;
int (*padTransmitByteHook)(PadPort *, int) = 0;
void (*padPrepareDataHook)(PadPort *) = 0;
int (*D_800B4694)(PadPort *) = 0;
PadPort *(*padPortLookupHook)(int) = 0;
int (*padPrepareCommandHook)(PadPort *) = 0;
int (*padBusyHook)(PadPort *) = 0;
void (*padProcessReplyHook)(PadPort *) = 0;
void (*padFinishReplyHook)(PadPort *) = 0;
void (*padVsyncPollHook)(void) = 0;
void (*D_800B46B0)(void) = 0;
void (*D_800B46B4)(void) = 0;
PadPort *padPorts = 0;
int padCommunicationActive = 0;
int D_800B46C0 = 0;
int padCurrentPort = 0;
int padSerialStep = 0;
int D_800B46CC = 0;
int padMultitapEnabled = 0;
