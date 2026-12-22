#include "common.h"
#include "sdk_internal.h"

/* Driver callbacks followed by the active port array and polling state. */
void (*D_800B4684)(int) = 0;
void (*D_800B4688)(void *) = 0;
int (*D_800B468C)(PadPort *, int) = 0;
void (*D_800B4690)(PadPort *) = 0;
int (*D_800B4694)(PadPort *) = 0;
PadPort *(*D_800B4698)(int) = 0;
int (*D_800B469C)(PadPort *) = 0;
int (*D_800B46A0)(PadPort *) = 0;
void (*D_800B46A4)(PadPort *) = 0;
void (*D_800B46A8)(PadPort *) = 0;
void (*D_800B46AC)(void) = 0;
void (*D_800B46B0)(void) = 0;
void (*D_800B46B4)(void) = 0;
PadPort *D_800B46B8 = 0;
int D_800B46BC = 0;
int D_800B46C0 = 0;
int D_800B46C4 = 0;
int D_800B46C8 = 0;
int D_800B46CC = 0;
int D_800B46D0 = 0;
