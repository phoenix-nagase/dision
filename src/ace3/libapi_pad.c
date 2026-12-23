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
#include "ace3/functions.h"

int ReadInitPadFlag(void);
int func_800AFAC4(void);   /* RemovePatchPad */
void SetInitPadFlag(int value);
void SysDeqIntRP(int arg, void *p);
int func_800AFB64(void);   /* _IsVSync */
int func_800AFAFC(void);   /* _Pad1 */
extern volatile unsigned int *D_800BCB3C;   /* isvsync_intr_regs */
extern volatile unsigned short *D_800BCB38;   /* pad1_port_regs */
extern int D_800BCB34;   /* pad_init_flag */
extern void *D_800CBFB8;   /* link at the head of the pad patch interrupt record */

void SetInitPadFlag(int value) {
    D_800BCB34 = value;
}

int ReadInitPadFlag(void) {
    return D_800BCB34;
}

void PAD_init(int a, int b, int c, int d)
{
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    func_800AFA4C();
    PAD_init2(a, b, c, d);
    D_800BCB34 = 1;
}

int InitPAD(char *a, int b, char *c, int d)
{
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    func_800AFA4C();
    InitPAD2(a, b, c, d);
    D_800BCB34 = 1;
    return 1;
}

int StartPAD(void)
{
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
    return 1;
}

void DisablePAD(void);
void StopPAD2(void);

void StopPAD(void)
{
    DisablePAD();
    StopPAD2();
    func_800AFAC4();
    D_800BCB34 = 0;
}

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
    int pad[2];     D_800BCB38[5] = 0;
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
