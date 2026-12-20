#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void InterruptCallback(int a, int b);
int printf(char *fmt, ...);
extern volatile int *D_8019469C;   /* intr_dma_madr_reg: the DMA channels' registers */
extern volatile unsigned int *D_80194678;   /* intr_dicr_reg */
DmaHandler dmaHandlers[8] = {0};
void func_8012D480(DmaHandler *p, int n);   /* intr_dma_memclr */
DmaHandler func_8012D3D4(int index, DmaHandler func);   /* setIntrDMA */
DmaSetter startIntrDMA(void);
void func_8012D254(void);   /* trapIntrDMA */

/* Clears the table at dmaHandlers and the DMA word D_80194678 points at, registers
   func_8012D254 for slot 3, and returns func_8012D3D4. */
DmaSetter startIntrDMA(void) {
    func_8012D480(dmaHandlers, 8);
    *D_80194678 = 0;
    InterruptCallback(3, (int) func_8012D254);
    return func_8012D3D4;
}

/* trapIntrDMA: while DMA interrupts are flagged, acknowledges each and calls
   its callback; reports a bus error with each channel's address register. */
void func_8012D254(void) {
    unsigned int mask;
    int i;

    while ((mask = (*D_80194678 >> 24) & 0x7F) != 0) {
        for (i = 0; mask && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_80194678 &= (1 << (i + 24)) | 0xFFFFFF;
                if (dmaHandlers[i])
                    dmaHandlers[i]();
            }
        }
    }
    if ((*D_80194678 & 0xFF000000) == 0x80000000 || (*D_80194678 & 0x8000)) {
        printf("DMA bus error: code=%08x\n", *D_80194678);
        for (i = 0; i < 7; i++)
            printf("MADR[%d]=%08x\n", i, D_8019469C[i * 4]);
    }
}

/* setIntrDMA: installs func as the callback of DMA channel index, enabling
   or disabling its interrupt; returns the previous callback. */
DmaHandler func_8012D3D4(int index, DmaHandler func) {
    DmaHandler prev;

    prev = dmaHandlers[index];
    if (func != prev) {
        if (func) {
            dmaHandlers[index] = func;
            *D_80194678 = (*D_80194678 & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            dmaHandlers[index] = 0;
            *D_80194678 = ((*D_80194678 & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void func_8012D480(DmaHandler *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
