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

void InterruptCallback(int a, int b);
extern int D_800B6174;   /* Vcount */
void func_800A2A58(int *p, int n);   /* intr_memclr */
extern int D_800B6154[8];   /* intr_vsync_callbacks */
extern volatile unsigned int *D_800B6178;   /* intr_vsync_rcnt_mode_reg */
int func_800A2A2C(int i, unsigned int v);   /* setIntrVSync */
void *startIntrVSync(void);
void func_800A29C0(void);   /* trapIntrVSync */

/* Sets the timer-1 mode word, clears the D_800B6154 table, registers func_800A29C0 for
   slot 0, and returns func_800A2A2C. */
void *startIntrVSync(void) {
    *D_800B6178 = 0x100;
    D_800B6174 = 0;
    func_800A2A58(D_800B6154, 8);
    InterruptCallback(0, (int) func_800A29C0);
    return (void *) func_800A2A2C;
}

/* trapIntrVSync */
/* Bumps the tick counter and calls every non-null callback in the D_800B6154 table. */
void func_800A29C0(void) {
    int i;
    int *p;
    D_800B6174++;
    for (i = 0, p = D_800B6154; i < 8; i++, p++) {
        if (*p) ((void(*)(void))*p)();
    }
}

/* setIntrVSync */
int func_800A2A2C(int i, unsigned int v) {
    int previous = D_800B6154[i];
    if (v != previous) {
        D_800B6154[i] = v;
    }
    return previous;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void func_800A2A58(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
