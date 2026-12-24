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
void clearIntrEnvWords(int *p, int n);

/* intrEnv; the table's pointer (six wrappers call an entry through it), the
   interrupt status and mask registers, the DMA control register and the
   count of interrupts that stayed pending. */
extern IntrEnv D_801935A0;
extern void (**D_80194628)(void);
extern volatile unsigned short *D_8019462C;
extern volatile unsigned short *D_80194630;
extern volatile unsigned int *D_80194634;
extern int interruptTimeoutCount;
/* "unexpected interrupt(%04x)\n" and "intr timeout(%04x:%04x)\n". */
extern char D_8012326C[];
extern char D_80123288[];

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
