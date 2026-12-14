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
extern int D_80194668;   /* Vcount */
void func_8012D1D8(int *p, int n);   /* intr_memclr */
extern int D_80194648[8];   /* intr_vsync_callbacks */
extern volatile unsigned int *D_8019466C;   /* intr_vsync_rcnt_mode_reg */
void func_8012D1AC(int i, unsigned int v);   /* setIntrVSync */
void *startIntrVSync(void);
void func_8012D140(void);   /* trapIntrVSync */

/* Sets the timer-1 mode word, clears the D_80194648 table, registers func_8012D140 for
   slot 0, and returns func_8012D1AC. */
void *startIntrVSync(void) {
    *D_8019466C = 0x100;
    D_80194668 = 0;
    func_8012D1D8(D_80194648, 8);
    InterruptCallback(0, (int) func_8012D140);
    return (void *) func_8012D1AC;
}

/* trapIntrVSync */
/* Bumps the tick counter and calls every non-null callback in the D_80194648 table. */
void func_8012D140(void) {
    int i;
    int *p;
    D_80194668++;
    for (i = 0, p = D_80194648; i < 8; i++, p++) {
        if (*p) ((void(*)(void))*p)();
    }
}

/* setIntrVSync */
void func_8012D1AC(int i, unsigned int v) {
    if (v != D_80194648[i]) {
        D_80194648[i] = v;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr_vb", func_8012D1D8);
