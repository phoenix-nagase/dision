#include "common.h"

int padInitFlag = 0;
volatile unsigned short *padPatchSerialRegs = (volatile unsigned short *)0x1F801040;
volatile unsigned int *padPatchIrqRegs = (volatile unsigned int *)0x1F801070;

/* The priority 1 interrupt record has the same layout as LIBPAD's PadVsync.
 * Startup takes the address of the link word as its initial heap boundary. */
void *padPatchRecordLink;
int (*padPatchHandler)(void);
int (*padPatchPoll)(void);
int padPatchReserved;

/* _patch_pad saves ra across its BIOS calls. */
u32 padPatchSavedReturn;
