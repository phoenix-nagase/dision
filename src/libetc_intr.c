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
unsigned short SetIntrMask(unsigned short value);
void VSyncCallbacks(void);
extern IntrEnv intrEnv;
extern void (**D_80194628)(void);   /* intr_callbacks_ptr */
extern volatile unsigned int *D_80194634;   /* intr_dpcr_reg */
extern volatile unsigned short *D_80194630;   /* intr_i_mask_reg */
extern volatile unsigned short *D_8019462C;   /* intr_i_stat_reg */
void func_8012CFE4(int *p, int n);   /* intr_memclr */
int setjmp(int *);
IntrEnv *func_8012CADC(void);   /* startIntr */
DmaSetter startIntrDMA(void);
void *startIntrVSync(void);
void func_8012CBB4(void);   /* trapIntr */

int ResetCallback(void) {
    return (int)((IntrEnv *(*)(void))D_80194628[3])();
}

/* Slot 2 returns the previous handler, used for interrupt chaining. */
InterruptHandler InterruptCallback(int channel, InterruptHandler handler) {
    return ((InterruptSetter)D_80194628[2])(channel, handler);
}

/* Its five call sites all set two argument registers, so the arguments are
   forwarded explicitly here. The other entries in this family are left taking
   none: their call sites disagree about arity, which is what a thunk relying on
   register pass-through looks like. */
DmaHandler DMACallback(int channel, DmaHandler handler) {
    return ((DmaSetter)D_80194628[1])(channel, handler);
}

int VSyncCallback(void(*a)(void)) {
    return ((int (*)(int, unsigned int))D_80194628[5])(4, (unsigned int)a);
}

void VSyncCallbacks(void) {
    D_80194628[5]();
}

int StopCallback(void) {
    return (int)((IntrEnv *(*)(void))D_80194628[4])();
}

int RestartCallback(void) {
    return (int)((IntrEnv *(*)(void))D_80194628[6])();
}

int CheckCallback(void) {
    return intrEnv.inInterrupt;
}

unsigned short GetIntrMask(void) {
    return *D_80194630;
}

unsigned short SetIntrMask(unsigned short value) {
    unsigned short previous;

    previous = *D_80194630;
    *D_80194630 = value;
    return previous;
}

/* startIntr */
IntrEnv *func_8012CADC(void)
{
    if (intrEnv.started)
        return 0;

    *D_8019462C = *D_80194630 = 0;
    *D_80194634 = 0x33333333;

    func_8012CFE4((int *)&intrEnv, sizeof(intrEnv) / sizeof(int));
    if (setjmp(intrEnv.jmpbuf))
        func_8012CBB4();

    intrEnv.jmpbuf[1] = (int)&intrEnv.stack[1004];
    HookEntryInt(intrEnv.jmpbuf);

    intrEnv.started = 1;
    D_80194628[5] = (void (*)(void))startIntrVSync();
    D_80194628[1] = (void (*)(void))startIntrDMA();
        ((void (*)())_96_remove)((void *)D_80194628);
    ExitCriticalSection();

    return &intrEnv;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr", func_8012CBB4);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr", func_8012CD84);

/* stopIntr: unhooks the handler and masks every interrupt, saving the
   masks for restartIntr. */
IntrEnv *func_8012CECC(void) {
    if (intrEnv.started == 0)
        return 0;

    EnterCriticalSection();
    intrEnv.saveMask = *D_80194630;
    intrEnv.savePcr = *D_80194634;
    *D_8019462C = *D_80194630 = 0;
    *D_80194634 &= 0x77777777;
    ResetEntryInt();
    intrEnv.started = 0;
    return &intrEnv;
}

/* restartIntr: hooks the handler again and restores the masks stopIntr
   saved. */
IntrEnv *func_8012CF6C(void) {
    if (intrEnv.started)
        return 0;

    HookEntryInt(intrEnv.jmpbuf);
    intrEnv.started = 1;
    *D_80194630 = intrEnv.saveMask;
    *D_80194634 = intrEnv.savePcr;
    ExitCriticalSection();
    return &intrEnv;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void func_8012CFE4(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
