#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int printf(char *fmt, ...);
extern volatile int *intrMadr;
extern volatile unsigned int *dicrReg;   /* intr_dicr_reg */
DmaHandler dmaHandlers[8] = {0};
void clearDmaHandlers(DmaHandler *p, int n);   /* intr_dma_memclr */
DmaHandler setDmaChannelHandler(int index, DmaHandler func);   /* setIntrDMA */
DmaSetter startIntrDMA(void);
void dispatchDmaInterrupts(void);   /* trapIntrDMA */

/* Clears the table at dmaHandlers and the DMA word dicrReg points at, registers
   dispatchDmaInterrupts for slot 3, and returns setDmaChannelHandler. */
DmaSetter startIntrDMA(void) {
    clearDmaHandlers(dmaHandlers, 8);
    *dicrReg = 0;
    InterruptCallback(3, dispatchDmaInterrupts);
    return setDmaChannelHandler;
}

/* Acknowledge each pending DMA interrupt and call its channel handler.
   On a bus error, report the address register for every channel. */
void dispatchDmaInterrupts(void) {
    unsigned int mask;
    int i;

    while ((mask = (*dicrReg >> 24) & 0x7F) != 0) {
        for (i = 0; mask && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *dicrReg &= (1 << (i + 24)) | 0xFFFFFF;
                if (dmaHandlers[i])
                    dmaHandlers[i]();
            }
        }
    }
    if ((*dicrReg & 0xFF000000) == 0x80000000 || (*dicrReg & 0x8000)) {
        printf("DMA bus error: code=%08x\n", *dicrReg);
        for (i = 0; i < 7; i++)
            printf("MADR[%d]=%08x\n", i, intrMadr[i * 4]);
    }
}

/* setIntrDMA: installs func as the callback of DMA channel index, enabling
   or disabling its interrupt; returns the previous callback. */
DmaHandler setDmaChannelHandler(int index, DmaHandler func) {
    DmaHandler prev;

    prev = dmaHandlers[index];
    if (func != prev) {
        if (func) {
            dmaHandlers[index] = func;
            *dicrReg = (*dicrReg & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            dmaHandlers[index] = 0;
            *dicrReg = ((*dicrReg & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void clearDmaHandlers(DmaHandler *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
