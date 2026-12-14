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
