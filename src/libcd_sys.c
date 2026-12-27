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

int CD_datasync(int mode);
void CD_flush(void);
int CD_getsector(int a0, int a1);
int CD_getsector2(int a0, int a1);   /* CD_getsector */
int CD_ready(int mode, unsigned char *result);
int CD_sync(int mode, unsigned char *result);
int CD_vol(unsigned char *a);

int CdStatus(void) {
    return cdDriveStatus.byte;
}

int CdMode(void) {
    return cdLastMode;
}

int CdLastCom(void) {
    return cdLastCommand;
}

CdlLOC *CdLastPos(void) {
    return &cdLastPosition;
}

void CD_initintr(void);
int CD_init(void);
int CD_initvol(void);

int CdReset(int mode)
{
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init() != 0)
        return 0;
    if (mode == 1) {
        /* FAKE(asm): the SDK copies the volume result to v1 before branching. */
        register int status __asm__("$3") = CD_initvol();
        /* FAKE(asm): consume v1 here so PSX GCC retains the copy. */
        __asm__ volatile("" : : "r"(status));
        if (status != 0)
            return 0;
    }
    return 1;
}

void CdFlush(void) {
    CD_flush();
}

int CdSetDebug(int value) {
    int previous = cdDebugLevel;

    cdDebugLevel = value;
    return previous;
}

extern const char cdUnknownName[];

/* FAKE(section): The word-aligned SYS pool follows the fallback in .rodata. */
#define CD_SYS_STRING __attribute__((section(".rodata"), aligned(4)))
const char cdCommandName1B[] CD_SYS_STRING = "CdlReadS";
const char cdCommandName16[] CD_SYS_STRING = "CdlSeekP";
const char cdCommandName15[] CD_SYS_STRING = "CdlSeekL";
const char cdCommandName14[] CD_SYS_STRING = "CdlGetTD";
const char cdCommandName13[] CD_SYS_STRING = "CdlGetTN";
const char cdCommandName11[] CD_SYS_STRING = "CdlGetlocP";
const char cdCommandName10[] CD_SYS_STRING = "CdlGetlocL";
const char cdUnusedName[] CD_SYS_STRING = "?";
const char cdCommandName0E[] CD_SYS_STRING = "CdlSetmode";
const char cdCommandName0D[] CD_SYS_STRING = "CdlSetfilter";
const char cdCommandName0C[] CD_SYS_STRING = "CdlDemute";
const char cdCommandName0B[] CD_SYS_STRING = "CdlMute";
const char cdCommandName0A[] CD_SYS_STRING = "CdlReset";
const char cdCommandName09[] CD_SYS_STRING = "CdlPause";
const char cdCommandName08[] CD_SYS_STRING = "CdlStop";
const char cdCommandName07[] CD_SYS_STRING = "CdlStandby";
const char cdCommandName06[] CD_SYS_STRING = "CdlReadN";
const char cdCommandName05[] CD_SYS_STRING = "CdlBackward";
const char cdCommandName04[] CD_SYS_STRING = "CdlForward";
const char cdCommandName03[] CD_SYS_STRING = "CdlPlay";
const char cdCommandName02[] CD_SYS_STRING = "CdlSetloc";
const char cdCommandName01[] CD_SYS_STRING = "CdlNop";
const char cdCommandName00[] CD_SYS_STRING = "CdlSync";
const char cdInterruptName5[] CD_SYS_STRING = "DiskError";
const char cdInterruptName4[] CD_SYS_STRING = "DataEnd";
const char cdInterruptName3[] CD_SYS_STRING = "Acknowledge";
const char cdInterruptName2[] CD_SYS_STRING = "Complete";
const char cdInterruptName1[] CD_SYS_STRING = "DataReady";
const char cdInterruptName0[] CD_SYS_STRING = "NoIntr";
#undef CD_SYS_STRING

extern const char *cdCommandNames[32];
extern const char *cdInterruptNames[8];

/* The SDK returns char * even for read-only diagnostic names. */
char *CdComstr(u_char id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 0x1C) {
        return (char *)cdUnknownName;
    }
    return (char *)cdCommandNames[index];
}

char *CdIntstr(u_char id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 7) {
        return (char *)cdUnknownName;
    }
    return (char *)cdInterruptNames[index];
}

/* Forwards both its arguments and the result: its callers pass two values
   and test what comes back. */
int CdSync(int a, u_char *b) {
    return CD_sync(a, (unsigned char *)b);
}

int CdReady(int mode, u_char *result) {
    return CD_ready(mode, result);
}

CdlCB CdSyncCallback(CdlCB value) {
    CdlCB previous = cdSyncHandler;

    cdSyncHandler = value;
    return previous;
}

CdlCB CdReadyCallback(CdlCB value) {
    CdlCB previous = cdReadyHandler;

    cdReadyHandler = value;
    return previous;
}

extern int cdNeedsSetloc[32];
int CD_cw(u_char com, u_char *param, u_char *result, int mode);

/* Keep setup commands from calling the client's sync handler. A failed
   Setloc consumes the attempt without issuing the requested command. */
static inline int cdIssueCommand(u_char com, u_char *param, u_char *result, int mode)
{
    int count;
    CdlCB old = cdSyncHandler;

    for (count = 4; count--;) {
        cdSyncHandler = 0;
        if (com != 1 && (cdDriveStatus.byte & 0x10))
            CD_cw(1, 0, 0, 0);
        if (!param || !cdNeedsSetloc[com] || CD_cw(2, param, result, 0) == 0) {
            cdSyncHandler = old;
            if (CD_cw(com, param, result, mode) == 0)
                return 0;
        }
    }
    cdSyncHandler = old;
    return -1;
}

int CdControl(u_char com, u_char *param, u_char *result)
{
    return cdIssueCommand(com, param, result, 0) + 1;
}

int CdControlF(u_char com, u_char *param)
{
    return cdIssueCommand(com, param, 0, 1) + 1;
}

int CdControlB(u_char com, u_char *param, u_char *result)
{
    if (cdIssueCommand(com, param, result, 0))
        return 0;
    return CD_sync(0, result) == 2;
}

int CdMix(CdlATV *vol) {
    CD_vol((unsigned char *)vol);
    return 1;
}

int CdGetSector(void *madr, int size) {
    return CD_getsector((int)madr, size) == 0;
}

int CdGetSector2(void *madr, int size) {
    return CD_getsector2((int)madr, size) == 0;
}

DmaHandler CdDataCallback(DmaHandler func)
{
    return DMACallback(3, func);
}

int CdDataSync(int mode) {
    return CD_datasync(mode);
}

#define itob(v) ((v) / 10 * 16 + (v) % 10)

CdlLOC *CdIntToPos(int i, CdlLOC *p) {
    i += 150;
    p->sector = itob(i % 75);
    i /= 75;
    p->second = itob(i % 60);
    i /= 60;
    p->minute = itob(i);
    return p;
}

/* CdPosToInt: converts a BCD minute/second/frame position to a sector number. */
int CdPosToInt(CdlLOC *p) {
    return ((((p->minute >> 4) * 10 + (p->minute & 0xF)) * 60 + ((p->second >> 4) * 10 + (p->second & 0xF))) * 75
            + ((p->sector >> 4) * 10 + (p->sector & 0xF))) - 150;
}
