#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void InterruptCallback(int a, int b);
int printf(char *fmt, ...);
extern volatile int *D_800B61A8;   /* intr_dma_madr_reg: the DMA channels' registers */
extern volatile unsigned int *D_800B6184;   /* intr_dicr_reg */
extern int D_800B6188[8];   /* intr_dma_callbacks */
void func_800A2D00(int *p, int n);   /* intr_dma_memclr */
void *func_800A2C54(int index, void *func);   /* setIntrDMA */
void *startIntrDMA(void);
void func_800A2AD4(void);   /* trapIntrDMA */

/* Clears the table at D_800B6188 and the DMA word D_800B6184 points at, registers
   func_800A2AD4 for slot 3, and returns func_800A2C54. */
void *startIntrDMA(void) {
    func_800A2D00(D_800B6188, 8);
    *D_800B6184 = 0;
    InterruptCallback(3, (int) func_800A2AD4);
    return (void *) func_800A2C54;
}

/* trapIntrDMA: while DMA interrupts are flagged, acknowledges each and calls
   its callback; reports a bus error with each channel's address register. */
void func_800A2AD4(void) {
    unsigned int mask;
    int i;

    while ((mask = (*D_800B6184 >> 24) & 0x7F) != 0) {
        for (i = 0; mask && i < 7; i++, mask >>= 1) {
            if (mask & 1) {
                *D_800B6184 &= (1 << (i + 24)) | 0xFFFFFF;
                if (D_800B6188[i])
                    ((void (*)(void))D_800B6188[i])();
            }
        }
    }
    if ((*D_800B6184 & 0xFF000000) == 0x80000000 || (*D_800B6184 & 0x8000)) {
        printf("DMA bus error: code=%08x\n", *D_800B6184);
        for (i = 0; i < 7; i++)
            printf("MADR[%d]=%08x\n", i, D_800B61A8[i * 4]);
    }
}

/* setIntrDMA: installs func as the callback of DMA channel index, enabling
   or disabling its interrupt; returns the previous callback. */
void *func_800A2C54(int index, void *func) {
    void *prev;

    prev = (void *)D_800B6188[index];
    if (func != prev) {
        if (func) {
            D_800B6188[index] = (int)func;
            *D_800B6184 = (*D_800B6184 & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            D_800B6188[index] = 0;
            *D_800B6184 = ((*D_800B6184 & 0xFFFFFF) | 0x800000) & ~(1 << (index + 16));
        }
    }
    return prev;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void func_800A2D00(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
