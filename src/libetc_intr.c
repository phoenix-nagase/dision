#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "sdk_internal.h"

/* LIBETC INTR.OBJ (intr.c 1.75): the interrupt environment and the callback
   entry points that go through its table. */

extern int printf(char *fmt, ...);
extern void ChangeClearRCnt(int, int);
extern void ResetEntryInt(void);
extern void HookEntryInt(int *);
extern int setjmp(int *);
extern void *startIntrVSync(void);
extern void *startIntrDMA(void);

void func_8012CBB4(void);
void func_8012CFE4(int *p, int n);

/* intrEnv; the table's pointer (six wrappers call an entry through it), the
   interrupt status and mask registers, the DMA control register and the
   count of interrupts that stayed pending. */
extern IntrEnv D_801935A0;
extern void (**D_80194628)(void);
extern volatile unsigned short *D_8019462C;
extern volatile unsigned short *D_80194630;
extern volatile unsigned int *D_80194634;
extern int D_80194638;
/* "unexpected interrupt(%04x)\n" and "intr timeout(%04x:%04x)\n". */
extern char D_8012326C[];
extern char D_80123288[];

int ResetCallback(void) {
    D_80194628[3]();
}

/* Its call sites set two argument registers, so they are forwarded. */
void InterruptCallback(int a, int b) {
    ((void (*)(int, int)) D_80194628[2])(a, b);
}

void DMACallback(int a, int b) {
    ((void (*)(int, int)) D_80194628[1])(a, b);
}

int VSyncCallback(void (*f)(void)) {
    ((void (*)(int, void (*)(void))) D_80194628[5])(4, f);
}

void VSyncCallbacks(int a, int b) {
    ((void (*)(int, int)) D_80194628[5])(a, b);
}

int StopCallback(void) {
    D_80194628[4]();
}

int RestartCallback(void) {
    D_80194628[6]();
}

int CheckCallback(void) {
    return D_801935A0.inInterrupt;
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
IntrEnv *func_8012CADC(void) {
    if (D_801935A0.started)
        return 0;

    *D_8019462C = *D_80194630 = 0;
    *D_80194634 = 0x33333333;

    func_8012CFE4((int *)&D_801935A0, sizeof(D_801935A0) / sizeof(int));
    if (setjmp(D_801935A0.jmpbuf))
        func_8012CBB4();

    D_801935A0.jmpbuf[1] = (int)&D_801935A0.stack[1004];
    HookEntryInt(D_801935A0.jmpbuf);

    D_801935A0.started = 1;
    D_80194628[5] = (void (*)(void))startIntrVSync();
    D_80194628[1] = (void (*)(void))startIntrDMA();
    /* _96_remove takes no argument; the library passes one. */
    ((void (*)())_96_remove)((void *)D_80194628);
    ExitCriticalSection();

    return &D_801935A0;
}

/* trapIntr: while enabled interrupts are pending, acknowledges each and
   calls its handler; reports an interrupt that stays pending. */
INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr", func_8012CBB4);

/* setIntr: installs func as the handler of interrupt index, enabling or
   disabling its bit in the interrupt mask; returns the previous handler. */
INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr", func_8012CD84);

/* stopIntr */
INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr", func_8012CECC);

/* restartIntr: hooks the handler again and restores the masks stopIntr
   saved. */
INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr", func_8012CF6C);

/* memclr (the object's static): clears n words from p. */
INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr", func_8012CFE4);
