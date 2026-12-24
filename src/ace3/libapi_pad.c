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
int dequeuePadPatchInterrupt(void);   /* RemovePatchPad */
void SetInitPadFlag(int value);
void SysDeqIntRP(int arg, void *p);
int isPadVBlankPending(void);   /* _IsVSync */
int handlePadPatchVBlank(void);   /* _Pad1 */
extern volatile unsigned int *padPatchIrqRegs;   /* isvsync_intr_regs */
extern volatile unsigned short *padPatchSerialRegs;   /* pad1_port_regs */
extern int padInitFlag;   /* pad_init_flag */
extern void *padPatchRecordLink;   /* link at the head of the pad patch interrupt record */

void SetInitPadFlag(int value) {
    padInitFlag = value;
}

int ReadInitPadFlag(void) {
    return padInitFlag;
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
    padInitFlag = 1;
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
    padInitFlag = 1;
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
    dequeuePadPatchInterrupt();
    padInitFlag = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libapi_pad", func_800AFA4C);

/* RemovePatchPad */
int dequeuePadPatchInterrupt(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &padPatchRecordLink);
    ExitCriticalSection();
    return 1;
}

/* _Pad1 */
/* Clears a halfword of the port block, then spins ten iterations. */
int handlePadPatchVBlank(void) {
    volatile int i;
    int pad[2];     padPatchSerialRegs[5] = 0;
    i = 10;
    while (--i != -1) {
    }
    return 0;
}

/* Returns 1 when the vertical-blank interrupt is both enabled and pending. */
int isPadVBlankPending(void) {
    if ((padPatchIrqRegs[1] & 1) == 0 || (padPatchIrqRegs[0] & 1) == 0)
        return 0;
    return 1;
}
