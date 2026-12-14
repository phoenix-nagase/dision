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

int ReadInitPadFlag(void);
int func_800AFAC4(void);   /* RemovePatchPad */
void SetInitPadFlag(int value);
void SysDeqIntRP(int arg, void *p);
int func_800AFB64(void);   /* _IsVSync */
int func_800AFAFC(void);   /* _Pad1 */
extern volatile unsigned int *D_800BCB3C;   /* isvsync_intr_regs */
extern volatile unsigned short *D_800BCB38;   /* pad1_port_regs */
extern int D_800BCB34;   /* pad_init_flag */
extern int D_800CBFB8;   /* pad_patch_chain */

void SetInitPadFlag(int value) {
    D_800BCB34 = value;
}

int ReadInitPadFlag(void) {
    return D_800BCB34;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libapi_pad", PAD_init);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libapi_pad", InitPAD);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libapi_pad", StartPAD);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libapi_pad", StopPAD);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libapi_pad", func_800AFA4C);

/* RemovePatchPad */
int func_800AFAC4(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &D_800CBFB8);
    ExitCriticalSection();
    return 1;
}

/* _Pad1 */
/* Clears a halfword of the port block, then spins ten iterations. */
int func_800AFAFC(void) {
    volatile int i;
    int pad[2]; /* FAKE(pad): frame size */

    D_800BCB38[5] = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

/* _IsVSync */
/* Returns 1 when the vertical-blank interrupt is both enabled and pending. */
int func_800AFB64(void) {
    if ((D_800BCB3C[1] & 1) == 0 || (D_800BCB3C[0] & 1) == 0)
        return 0;
    return 1;
}
