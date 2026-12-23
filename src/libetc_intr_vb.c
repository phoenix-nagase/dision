#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern int D_80194668;   /* Vcount */
void func_8012D1D8(int *p, int n);   /* intr_memclr */
extern int vsyncCallbackSlots[8];   /* intr_vsync_callbacks */
extern volatile unsigned int *timer1ModeReg;   /* intr_vsync_rcnt_mode_reg */
int func_8012D1AC(int i, unsigned int v);   /* setIntrVSync */
void *startIntrVSync(void);
void func_8012D140(void);   /* trapIntrVSync */

/* Sets the timer-1 mode word, clears the vsyncCallbackSlots table, registers func_8012D140 for
   slot 0, and returns func_8012D1AC. */
void *startIntrVSync(void) {
    *timer1ModeReg = 0x100;
    D_80194668 = 0;
    func_8012D1D8(vsyncCallbackSlots, 8);
    InterruptCallback(0, func_8012D140);
    return (void *) func_8012D1AC;
}

/* trapIntrVSync */
/* Bumps the tick counter and calls every non-null callback in the vsyncCallbackSlots table. */
void func_8012D140(void) {
    int i;
    int *p;
    D_80194668++;
    for (i = 0, p = vsyncCallbackSlots; i < 8; i++, p++) {
        if (*p) ((void(*)(void))*p)();
    }
}

/* setIntrVSync */
int func_8012D1AC(int i, unsigned int v) {
    int previous = vsyncCallbackSlots[i];
    if (v != previous) {
        vsyncCallbackSlots[i] = v;
    }
    return previous;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void func_8012D1D8(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
