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
        if (interruptTimeoutCount++ > 0x800) {
            printf(D_80123288, *D_8019462C, *D_80194630);
            interruptTimeoutCount = 0;
            *D_8019462C = 0;
        }
    } else {
        interruptTimeoutCount = 0;
    }
    D_801935A0.inInterrupt = 0;
    ReturnFromException();
}
