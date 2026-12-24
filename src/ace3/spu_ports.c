#include "common.h"
#include "psyq/libspu.h"

/* SPU register bank, DMA channel 4, DMA priority and SPU bus timing. */
volatile unsigned short *spuRegs = (volatile unsigned short *)0x1F801C00;
volatile unsigned int *spuDmaAddressReg = (volatile unsigned int *)0x1F8010C0;
volatile unsigned int *spuDmaBlockReg = (volatile unsigned int *)0x1F8010C4;
volatile unsigned int *spuDmaControlReg = (volatile unsigned int *)0x1F8010C8;
volatile unsigned int *spuDmaPriority = (volatile unsigned int *)0x1F8010F0;
volatile unsigned int *spuBusDelay = (volatile unsigned int *)0x1F801014;

unsigned short spuTransferStartUnits = 0;   /* Transfer start in SPU address units. */
int spuTransferMode = 0;   /* Transfer mode after normalization. */
int D_800B47E4 = 0;   /* Cleared by _spu_init. */

/* Address mode, shift, unit size and alignment mask for _spu_FsetRXXa. */
int spuAddressMode = 2;
int spuAddressShift = 3;
int spuAddressUnitBytes = 8;
int spuAddressMask = 7;

int spuTransferComplete = 1;   /* Transfer complete. */
SpuTransferCallbackProc volatile spuTransferCallback = 0;
volatile int spuIrqCallback = 0;   /* Cleared on initialization and quit. */

/* Cold initialization uploads one block before setting the voice addresses. */
unsigned short spuInitBlock[8] = {
    0x0707, 0x0707, 0x0707, 0x0707, 0x0707, 0x0707, 0x0707, 0x0707,
};

int spuDmaReading = 0;   /* DMA direction, 1 for read. */
unsigned int spuDmaBufferAddress = 0;   /* RAM address written to MADR. */
unsigned int spuDmaBlockCount = 0;   /* Number of 64-byte blocks. */
