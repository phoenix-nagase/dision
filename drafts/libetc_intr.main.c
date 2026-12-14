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
void func_8012CBB4(void) {
    int i;
    unsigned short mask;

    if (D_801935A0.started == 0) {
        printf(D_8012326C, *D_8019462C);
        ReturnFromException();
    }
    D_801935A0.inInterrupt = 1;
    while ((mask = D_801935A0.enMask & *D_8019462C & *D_80194630) != 0) {
        for (i = 0; mask && i < 11; i++, mask >>= 1) {
            if (mask & 1) {
                *D_8019462C = ~(1 << i);
                if (D_801935A0.handlers[i])
                    D_801935A0.handlers[i]();
            }
        }
    }
    if (*D_8019462C & *D_80194630) {
        if (D_80194638++ > 0x800) {
            printf(D_80123288, *D_8019462C, *D_80194630);
            D_80194638 = 0;
            *D_8019462C = 0;
        }
    } else {
        D_80194638 = 0;
    }
    D_801935A0.inInterrupt = 0;
    ReturnFromException();
}

/* setIntr: installs func as the handler of interrupt index, enabling or
   disabling its bit in the interrupt mask; returns the previous handler. */
void *func_8012CD84(int index, void *func) {
    void *prev;
    int mask;

    prev = D_801935A0.handlers[index];
    if (func != prev && D_801935A0.started) {
        mask = *D_80194630;
        *D_80194630 = 0;
        if (func) {
            D_801935A0.handlers[index] = func;
            mask |= 1 << index;
            D_801935A0.enMask |= 1 << index;
        } else {
            D_801935A0.handlers[index] = 0;
            mask &= ~(1 << index);
            D_801935A0.enMask &= ~(1 << index);
        }
        if (index == 0) {
            ChangeClearPAD(func == 0);
            ChangeClearRCnt(3, func == 0);
        }
        if (index == 4)
            ChangeClearRCnt(0, func == 0);
        if (index == 5)
            ChangeClearRCnt(1, func == 0);
        if (index == 6)
            ChangeClearRCnt(2, func == 0);
        *D_80194630 = mask;
    }
    return prev;
}

/* stopIntr */
IntrEnv *func_8012CECC(void) {
    if (D_801935A0.started == 0)
        return 0;

    EnterCriticalSection();
    D_801935A0.saveMask = *D_80194630;
    D_801935A0.savePcr = *D_80194634;
    *D_8019462C = *D_80194630 = 0;
    *D_80194634 &= 0x77777777;
    ResetEntryInt();
    D_801935A0.started = 0;
    return &D_801935A0;
}

/* restartIntr: hooks the handler again and restores the masks stopIntr
   saved. */
IntrEnv *func_8012CF6C(void) {
    if (D_801935A0.started)
        return 0;

    HookEntryInt(D_801935A0.jmpbuf);
    D_801935A0.started = 1;
    *D_80194630 = D_801935A0.saveMask;
    *D_80194634 = D_801935A0.savePcr;
    ExitCriticalSection();
    return &D_801935A0;
}

/* memclr (the object's static): clears n words from p. */
void func_8012CFE4(int *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}
