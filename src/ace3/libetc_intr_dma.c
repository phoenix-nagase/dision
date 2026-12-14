#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void InterruptCallback(int a, int b);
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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libetc_intr_dma", func_800A2AD4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libetc_intr_dma", func_800A2C54);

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
