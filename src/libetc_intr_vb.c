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

extern volatile int vblankCount;
void clearVSyncCallbackSlots(int *p, int n);   /* intr_memclr */
extern int vsyncCallbackSlots[8];   /* intr_vsync_callbacks */
extern volatile unsigned int *timer1ModeReg;   /* intr_vsync_rcnt_mode_reg */
int setVSyncCallbackSlot(int i, unsigned int v);   /* setIntrVSync */
void *startIntrVSync(void);
void dispatchVBlankCallbacks(void);   /* trapIntrVSync */

/* Sets the timer-1 mode word, clears the vsyncCallbackSlots table, registers dispatchVBlankCallbacks for
   slot 0, and returns setVSyncCallbackSlot. */
void *startIntrVSync(void) {
    *timer1ModeReg = 0x100;
    vblankCount = 0;
    clearVSyncCallbackSlots(vsyncCallbackSlots, 8);
    InterruptCallback(0, dispatchVBlankCallbacks);
    return (void *) setVSyncCallbackSlot;
}

/* trapIntrVSync */
/* Bumps the tick counter and calls every non-null callback in the vsyncCallbackSlots table. */
void dispatchVBlankCallbacks(void) {
    int i;
    int *p;
    int tick = vblankCount;
    vblankCount = tick + 1;
    for (i = 0, p = vsyncCallbackSlots; i < 8; i++, p++) {
        if (*p) ((void(*)(void))*p)();
    }
}

/* setIntrVSync */
int setVSyncCallbackSlot(int i, unsigned int v) {
    int previous = vsyncCallbackSlots[i];
    if (v != previous) {
        vsyncCallbackSlots[i] = v;
    }
    return previous;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void clearVSyncCallbackSlots(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
