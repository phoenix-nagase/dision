#include "common.h"
#include "psyq/stdio.h"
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
extern const char intrRevision[];
InterruptHandler func_800A26E4(int channel, InterruptHandler handler);   /* setIntr */
IntrEnv *stopIntr(void);   /* stopIntr */
IntrEnv *restartIntr(void);   /* restartIntr */
void clearIntrEnvWords(int *p, int n);   /* intr_memclr */
int setjmp(int *);
IntrEnv *startIntr(void);
DmaSetter startIntrDMA(void);
void *startIntrVSync(void);
void trapIntr(void);

IntrDispatch intrDispatch = {
    intrRevision, 0, func_800A26E4, startIntr,
    stopIntr, 0, restartIntr, &intrEnv
};
IntrDispatch *intrDispatchPtr = &intrDispatch;
volatile unsigned short *intrIStat = (volatile unsigned short *)0x1F801070;
volatile unsigned short *intrIMask = (volatile unsigned short *)0x1F801074;
volatile unsigned int *intrDpcr = (volatile unsigned int *)0x1F8010F0;

int ResetCallback(void) {
    return (int)intrDispatchPtr->start();
}

/* Slot 2 returns the previous handler, used for interrupt chaining. */
InterruptHandler InterruptCallback(int channel, InterruptHandler handler) {
    return intrDispatchPtr->setIntr(channel, handler);
}

DmaHandler DMACallback(int channel, DmaHandler handler) {
    return intrDispatchPtr->setDma(channel, handler);
}

int VSyncCallback(void(*a)(void)) {
    return ((int (*)(int, unsigned int))intrDispatchPtr->vsync)(4, (unsigned int)a);
}

void VSyncCallbacks(void) {
    ((void (*)(void))intrDispatchPtr->vsync)();
}

int StopCallback(void) {
    return (int)intrDispatchPtr->stop();
}

int RestartCallback(void) {
    return (int)intrDispatchPtr->restart();
}

int CheckCallback(void) {
    return intrEnv.inInterrupt;
}

unsigned short GetIntrMask(void) {
    return *intrIMask;
}

unsigned short SetIntrMask(unsigned short value) {
    unsigned short previous;

    previous = *intrIMask;
    *intrIMask = value;
    return previous;
}

IntrEnv *startIntr(void)
{
    if (intrEnv.started)
        return 0;

    *intrIStat = *intrIMask = 0;
    *intrDpcr = 0x33333333;

    clearIntrEnvWords((int *)&intrEnv, sizeof(intrEnv) / sizeof(int));
    if (setjmp(intrEnv.jmpbuf))
        trapIntr();

    intrEnv.jmpbuf[1] = (int)&intrEnv.stack[1004];
    HookEntryInt(intrEnv.jmpbuf);

    intrEnv.started = 1;
    intrDispatchPtr->vsync = startIntrVSync();
    intrDispatchPtr->setDma = startIntrDMA();
    ((void (*)())_96_remove)((void *)intrDispatchPtr);
    ExitCriticalSection();

    return &intrEnv;
}

const char intrRevision[] =
    "$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $";
const char unexpectedInterruptFormat[] = "unexpected interrupt(%04x)\n";
const char interruptTimeoutFormat[] = "intr timeout(%04x:%04x)\n";

extern int interruptTimeoutCount;

/* Drain pending sources in channel order. An enabled source that stays
 * pending after dispatch advances the SDK timeout counter. */
void trapIntr(void) {
    int i;
    unsigned short mask;

    if (intrEnv.started == 0) {
        printf(unexpectedInterruptFormat, *intrIStat);
        ReturnFromException();
    }
    intrEnv.inInterrupt = 1;
    while ((mask = intrEnv.enMask & *intrIStat & *intrIMask) != 0) {
        for (i = 0; mask && i < 11; i++, mask >>= 1) {
            if (mask & 1) {
                *intrIStat = ~(1 << i);
                if (intrEnv.handlers[i])
                    intrEnv.handlers[i]();
            }
        }
    }
    if (*intrIStat & *intrIMask) {
        if (interruptTimeoutCount++ > 0x800) {
            const char *fmt;
            int stat;
            int bits;
            fmt = interruptTimeoutFormat;
            /* FAKE(asm): load the format before sampling both volatile ports. */
            __asm__ volatile("" : : "r"(fmt));
            stat = *intrIStat;
            bits = *intrIMask;
            printf(fmt, stat, bits);
            interruptTimeoutCount = 0;
            *intrIStat = 0;
        }
    } else {
        interruptTimeoutCount = 0;
    }
    intrEnv.inInterrupt = 0;
    ReturnFromException();
}

extern void ChangeClearRCnt(int, int);

/* setIntr returns the old handler and changes the mask only while started. */
InterruptHandler func_800A26E4(int index, InterruptHandler func) {
    InterruptHandler prev;
    int mask;
    /* FAKE(asm): keep the updated interrupt mask in s3 across the counter calls. */
    register int updated __asm__("$19");

    prev = intrEnv.handlers[index];
    if (func != prev && intrEnv.started) {
        mask = *intrIMask;
        *intrIMask = 0;
        if (func) {
            intrEnv.handlers[index] = func;
            updated = mask | (1 << index);
            intrEnv.enMask |= 1 << index;
        } else {
            intrEnv.handlers[index] = 0;
            updated = mask & ~(1 << index);
            intrEnv.enMask &= ~(1 << index);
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
        *intrIMask = updated;
    }
    return prev;
}

/* stopIntr: unhooks the handler and masks every interrupt, saving the
   masks for restartIntr. */
IntrEnv *stopIntr(void) {
    if (intrEnv.started == 0)
        return 0;

    EnterCriticalSection();
    intrEnv.saveMask = *intrIMask;
    intrEnv.savePcr = *intrDpcr;
    *intrIStat = *intrIMask = 0;
    *intrDpcr &= 0x77777777;
    ResetEntryInt();
    intrEnv.started = 0;
    return &intrEnv;
}

/* restartIntr: hooks the handler again and restores the masks stopIntr
   saved. */
IntrEnv *restartIntr(void) {
    if (intrEnv.started)
        return 0;

    HookEntryInt(intrEnv.jmpbuf);
    intrEnv.started = 1;
    *intrIMask = intrEnv.saveMask;
    *intrDpcr = intrEnv.savePcr;
    ExitCriticalSection();
    return &intrEnv;
}

/* memclr (the object's static): clears n words from p. The count is
   taken down to -1 in a copy, inside a test for zero: `while (n--)` gives
   the same loop but GCC 2.7.2 then keeps an 8-byte frame retail lacks. */
void clearIntrEnvWords(int *p, int n) {
    int i;

    i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
            i--;
        } while (i != -1);
    }
}
