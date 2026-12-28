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
extern PadVsync padPatchRecord;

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
    installPadPatchInterrupt();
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
    installPadPatchInterrupt();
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

void SysEnqIntRP(int, void *);

int installPadPatchInterrupt(void)
{
    /* FAKE(asm): set the interrupt priority in a0 before loading the record. */
    register int slot __asm__("$4");
    int (**fields)(void);
    PadVsync *record;

    EnterCriticalSection();
    slot = 1;
    fields = &padPatchRecord.handler;
    /* FAKE(asm): both callbacks use the handler address as their base. */
    __asm__ volatile("" : "=r"(fields) : "0"(fields));
    record = (PadVsync *)((char *)fields - sizeof(record->link));
    record->handler = handlePadPatchVBlank;
    record->poll = isPadVBlankPending;
    padPatchRecord.link = 0;
    padPatchRecord.reserved = 0;
    SysDeqIntRP(slot, record);
    SysEnqIntRP(1, record);
    ExitCriticalSection();
    return 1;
}

/* RemovePatchPad */
int dequeuePadPatchInterrupt(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &padPatchRecord);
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
