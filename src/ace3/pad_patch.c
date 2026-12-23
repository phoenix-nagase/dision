#include "common.h"

int D_800BCB34 = 0;
volatile unsigned short *D_800BCB38 = (volatile unsigned short *)0x1F801040;
volatile unsigned int *D_800BCB3C = (volatile unsigned int *)0x1F801070;

/* The priority 1 interrupt record has the same layout as LIBPAD's PadVsync.
 * Startup takes the address of the link word as its initial heap boundary. */
void *D_800CBFB8;
int (*padPatchHandler)(void);
int (*padPatchPoll)(void);
int padPatchReserved;

/* _patch_pad saves ra across its BIOS calls. */
u32 padPatchSavedReturn;
