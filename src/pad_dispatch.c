#include "common.h"
#include "sdk_internal.h"

/* Driver callbacks followed by the active port array and polling state. */
PadPort *(*padPortLookupHook)(int) = 0;
int (*padPrepareCommandHook)(PadPort *) = 0;
int (*padBusyHook)(PadPort *) = 0;
void (*padProcessReplyHook)(PadPort *) = 0;
void (*padFinishReplyHook)(PadPort *) = 0;
void (*padVsyncPollHook)(void) = 0;
void (*D_80194ED4)(void) = 0;
void (*D_80194ED8)(void) = 0;
PadPort *padPorts = 0;
int padCommunicationActive = 0;
int D_80194EE4 = 0;
int padCurrentPort = 0;
int padSerialStep = 0;
int D_80194EF0 = 0;
int padMultitapEnabled = 0;
