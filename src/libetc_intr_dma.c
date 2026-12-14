#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void InterruptCallback(int a, int b);
extern volatile unsigned int *D_80194678;   /* intr_dicr_reg */
extern int D_8019467C[8];   /* intr_dma_callbacks */
void func_8012D480(int *p, int n);   /* intr_dma_memclr */
void *func_8012D3D4(int index, void *func);   /* setIntrDMA */
void *startIntrDMA(void);
void func_8012D254(void);   /* trapIntrDMA */

/* Clears the table at D_8019467C and the DMA word D_80194678 points at, registers
   func_8012D254 for slot 3, and returns func_8012D3D4. */
void *startIntrDMA(void) {
    func_8012D480(D_8019467C, 8);
    *D_80194678 = 0;
    InterruptCallback(3, (int) func_8012D254);
    return (void *) func_8012D3D4;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr_dma", func_8012D254);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr_dma", func_8012D3D4);

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void func_8012D480(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
