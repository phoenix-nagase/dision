#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

unsigned short GetIntrMask(void);
void HookEntryInt(int *);
void ResetEntryInt(void);
void InterruptCallback(int a, int b);
unsigned short SetIntrMask(unsigned short value);
void VSyncCallbacks(void);
extern IntrEnv D_800B50AC;   /* intrEnv */
extern void (**D_800B6134)(void);   /* intr_callbacks_ptr */
extern volatile unsigned int *D_800B6140;   /* intr_dpcr_reg */
extern volatile unsigned short *D_800B613C;   /* intr_i_mask_reg */
extern volatile unsigned short *D_800B6138;   /* intr_i_stat_reg */
void func_800A2944(int *p, int n);   /* intr_memclr */
int setjmp(int *);
IntrEnv *func_800A243C(void);   /* startIntr */
DmaSetter startIntrDMA(void);
void *startIntrVSync(void);
void func_800A2514(void);   /* trapIntr */

int ResetCallback(void) {
    D_800B6134[3]();
}

/* Its call sites set two argument registers, so they are forwarded. */
void InterruptCallback(int a, int b) {
    ((void (*)(int, int)) D_800B6134[2])(a, b);
}

/* Its five call sites all set two argument registers, so the arguments are
   forwarded explicitly here. The other entries in this family are left taking
   none: their call sites disagree about arity, which is what a thunk relying on
   register pass-through looks like. */
DmaHandler DMACallback(int channel, DmaHandler handler) {
    return ((DmaSetter)D_800B6134[1])(channel, handler);
}

int VSyncCallback(void(*a)(void)) {
    ((void (*)(int, int))D_800B6134[5])(4, (int)a);
}

void VSyncCallbacks(void) {
    D_800B6134[5]();
}

int StopCallback(void) {
    D_800B6134[4]();
}

int RestartCallback(void) {
    D_800B6134[6]();
}

int CheckCallback(void) {
    return D_800B50AC.inInterrupt;
}

unsigned short GetIntrMask(void) {
    return *D_800B613C;
}

unsigned short SetIntrMask(unsigned short value) {
    unsigned short previous;

    previous = *D_800B613C;
    *D_800B613C = value;
    return previous;
}

/* startIntr */
IntrEnv *func_800A243C(void)
{
    if (D_800B50AC.started)
        return 0;

    *D_800B6138 = *D_800B613C = 0;
    *D_800B6140 = 0x33333333;

    func_800A2944((int *)&D_800B50AC, sizeof(D_800B50AC) / sizeof(int));
    if (setjmp(D_800B50AC.jmpbuf))
        func_800A2514();

    D_800B50AC.jmpbuf[1] = (int)&D_800B50AC.stack[1004];
    HookEntryInt(D_800B50AC.jmpbuf);

    D_800B50AC.started = 1;
    D_800B6134[5] = (void (*)(void))startIntrVSync();
    D_800B6134[1] = (void (*)(void))startIntrDMA();
        ((void (*)())_96_remove)((void *)D_800B6134);
    ExitCriticalSection();

    return &D_800B50AC;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libetc_intr", func_800A2514);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libetc_intr", func_800A26E4);

/* stopIntr: unhooks the handler and masks every interrupt, saving the
   masks for restartIntr. */
IntrEnv *func_800A282C(void) {
    if (D_800B50AC.started == 0)
        return 0;

    EnterCriticalSection();
    D_800B50AC.saveMask = *D_800B613C;
    D_800B50AC.savePcr = *D_800B6140;
    *D_800B6138 = *D_800B613C = 0;
    *D_800B6140 &= 0x77777777;
    ResetEntryInt();
    D_800B50AC.started = 0;
    return &D_800B50AC;
}

/* restartIntr: hooks the handler again and restores the masks stopIntr
   saved. */
IntrEnv *func_800A28CC(void) {
    if (D_800B50AC.started)
        return 0;

    HookEntryInt(D_800B50AC.jmpbuf);
    D_800B50AC.started = 1;
    *D_800B613C = D_800B50AC.saveMask;
    *D_800B6140 = D_800B50AC.savePcr;
    ExitCriticalSection();
    return &D_800B50AC;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void func_800A2944(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
