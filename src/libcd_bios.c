#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"
#include "sdk_internal.h"

int CD_getsector(int a0, int a1);
void CD_initintr(void);
int CD_initvol(void);
void CD_set_test_parmnum(int value);
int CD_vol(unsigned char *a);
void cdDispatchInterrupts(void);

/* The bank selected through register 0 determines the roles of ports 1-3. */
extern volatile unsigned char *cdReg0;
extern volatile unsigned char *cdReg1;
extern volatile unsigned char *cdReg2;
extern volatile unsigned char *cdReg3;
extern volatile unsigned int *cdCommonDelay;
extern volatile unsigned short *cdSpuRegs;
extern volatile unsigned char cdInterruptStatus[3];
extern volatile unsigned int *cdRomDelay;
extern volatile unsigned int *cdDmaPriority;
extern volatile unsigned int *cdDmaAddress;
extern volatile unsigned int *cdDmaBlock;
extern volatile unsigned int *cdDmaControl;

extern char cdReadyResult[8];
extern char cdSyncResult[8];
extern CdCommandInfo cdCommandInfo;
extern char cdEndResult[8];
extern int cdWaitsForCompletion[32];
extern const char *cdCommandNames[32];
extern const char *cdInterruptNames[8];
extern int cdTimeoutFrame, cdTimeoutPolls;
extern const char *cdTimeoutCaller;
extern const char cdTimeoutMessage[], cdTimeoutState[];
void CD_flush(void);

static inline void copyResult(char *dst, volatile unsigned char *src)
{
    int count = 8;

    if (dst)
        while (count--)
            *dst++ = *src++;
}

/* getintr: acknowledge a stable interrupt and dispatch its result. */
int cdGetInterrupt(void)
{
    volatile unsigned char intr;
    volatile unsigned char data[8];
    int count, i;
    int error = 0;

    *cdReg0 = 1;
    intr = *cdReg3 & 7;
    if (!intr)
        return 0;
    while (intr != (*cdReg3 & 7))
        intr = *cdReg3 & 7;
    for (count = 0; count < 8; count++) {
        if (!(*cdReg0 & 0x20))
            break;
        data[count] = *cdReg1;
    }
    for (i = count; i < 8; i++)
        data[i] = 0;
    *cdReg0 = 1;
    *cdReg3 = 7;
    *cdReg2 = 7;

    if (intr != 3 || cdCommandInfo.ackHasStatus[cdLastCommand]) {
        if (!(cdDriveStatus.word & 0x10) && (data[0] & 0x10))
            cdLidOpenCount++;
        cdDriveStatus.word = data[0];
        cdStatusExtra = data[1];
        error = cdDriveStatus.word & 0x1d;
    }
    if (intr == 5) {
        if (cdDebugLevel > 0)
            printf("DiskError: ");
        if (cdDebugLevel > 0)
            printf("com=%s,code=(%02x:%02x)\n", cdCommandNames[cdLastCommand], cdDriveStatus.word, cdStatusExtra);
    }
    switch (intr) {
    case 3:
        if (error) {
            cdInterruptStatus[0] = 5;
            copyResult(cdSyncResult, data);
            return 2;
        }
        if (cdWaitsForCompletion[cdLastCommand]) {
            cdInterruptStatus[0] = 3;
            copyResult(cdSyncResult, data);
            return 1;
        }
        cdInterruptStatus[0] = 2;
        copyResult(cdSyncResult, data);
        return 2;
    case 2:
        cdInterruptStatus[0] = error ? 5 : 2;
        copyResult(cdSyncResult, data);
        return 2;
    case 1:
        if (error && count == 1)
            error = 0;
        cdInterruptStatus[1] = error ? 5 : 1;
        copyResult(cdReadyResult, data);
        *cdReg0 = 0;
        *cdReg3 = 0;
        return 4;
    case 4:
        cdInterruptStatus[1] = cdInterruptStatus[2] = 4;
        copyResult(cdEndResult, data);
        copyResult(cdReadyResult, data);
        return 4;
    case 5:
        cdInterruptStatus[0] = cdInterruptStatus[1] = 5;
        copyResult(cdSyncResult, data);
        copyResult(cdReadyResult, data);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
}

static inline int cdReportTimeout(const char **caller, const char **commands,
                                  volatile unsigned char *intr, const char **interrupts)
{
    int sync, ready;
    const char *readyName;

    puts(cdTimeoutMessage);
    sync = intr[0];
    ready = intr[1];
    readyName = interrupts[ready];
    printf(cdTimeoutState, *caller, commands[cdLastCommand], interrupts[sync], readyName);
    CD_flush();
    return -1;
}

/* Shared BIOS diagnostics in retail order. */
const char cdSyncName[] = "CD_sync";
const char cdReadyName[] = "CD_ready";
const char cdCommandTraceFormat[] = "%s...\n";
const char cdCommandMissingParam[] = "%s: no param\n";
const char cdCwName[] = "CD_cw";
const char cdBiosRevision[] = "$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $";

static inline int cdPollTimedOut(const char **caller, const char **commands,
                                 volatile unsigned char *intr, const char **interrupts)
{
    if (VSync(-1) > cdTimeoutFrame || cdTimeoutPolls++ > 0x3C0000)
        return cdReportTimeout(caller, commands, intr, interrupts);
    return 0;
}

int CD_sync(int mode, unsigned char *result)
{
    int flags;
    int bank;
    int status;
    volatile unsigned char *intr;
    volatile unsigned char *ready;
    int complete;
    const char **interrupts;
    const char **commands;
    int frame = VSync(-1);

    /* FAKE(asm): preserve mode in s6 and result in s7 across the initial VSync. */
    __asm__ volatile("" : : "r"(mode), "r"(result));
    cdTimeoutFrame = frame + 0x3C0;
    commands = cdCommandNames;
    interrupts = cdInterruptNames;
    intr = cdInterruptStatus;
    ready = intr + 1;
    complete = 2;
    cdTimeoutPolls = 0;
    cdTimeoutCaller = cdSyncName;

    for (;;) {
        if (cdPollTimedOut(&cdTimeoutCaller, commands, intr, interrupts))
            return -1;

        if (CheckCallback()) {
            bank = *cdReg0 & 3;
            while ((flags = cdGetInterrupt()) != 0) {
                if (flags & 4) {
                    if (cdReadyHandler)
                        cdReadyHandler(*ready, (unsigned char *)cdReadyResult);
                }
                if (flags & 2) {
                    if (cdSyncHandler)
                        cdSyncHandler(intr[0], (unsigned char *)cdSyncResult);
                }
            }
            *cdReg0 = bank;
        }

        status = intr[0];
        if (status == complete || status == 5) {
            intr[0] = complete;
            copyResult((char *)result, (unsigned char *)cdSyncResult);
            return status;
        }
        if (mode)
            break;
    }
    return 0;
}

int CD_ready(int mode, unsigned char *result)
{
    int flags;
    int bank;
    int status;
    const char **commands;
    int frame = VSync(-1);

    /* FAKE(asm): preserve mode in s7 across the initial VSync. */
    __asm__ volatile("" : : "r"(mode));
    cdTimeoutFrame = frame + 0x3C0;
    commands = cdCommandNames;
    cdTimeoutPolls = 0;
    cdTimeoutCaller = cdReadyName;

    for (;;) {
        if (cdPollTimedOut(&cdTimeoutCaller, commands, cdInterruptStatus, cdInterruptNames))
            return -1;

        if (CheckCallback()) {
            bank = *cdReg0 & 3;
            while ((flags = cdGetInterrupt()) != 0) {
                if (flags & 4) {
                    if (cdReadyHandler)
                        cdReadyHandler(cdInterruptStatus[1], (unsigned char *)cdReadyResult);
                }
                if (flags & 2) {
                    if (cdSyncHandler)
                        cdSyncHandler(cdInterruptStatus[0], (unsigned char *)cdSyncResult);
                }
            }
            *cdReg0 = bank;
        }

        status = cdInterruptStatus[2];
        if (status) {
            cdInterruptStatus[2] = 0;
            copyResult((char *)result, (unsigned char *)cdEndResult);
            return status;
        }

        status = cdInterruptStatus[1];
        if (status) {
            cdInterruptStatus[1] = 0;
            copyResult((char *)result, (unsigned char *)cdReadyResult);
            return status;
        }

        if (mode)
            return 0;
    }
}

static inline int cdCommandTimedOut(const char **names, const char **caller)
{
    if (VSync(-1) > cdTimeoutFrame || cdTimeoutPolls++ > 0x3C0000) {
        return cdReportTimeout(caller, names, cdInterruptStatus, cdInterruptNames);
    }
    return 0;
}

static inline void cdDrainCommandInterrupts(void)
{
    unsigned char bank = *cdReg0 & 3;
    int result;

    while ((result = cdGetInterrupt()) != 0) {
        if ((result & 4) && cdReadyHandler)
            cdReadyHandler(cdInterruptStatus[1], (u8 *)cdReadyResult);
        if ((result & 2) && cdSyncHandler)
            cdSyncHandler(cdInterruptStatus[0], (u8 *)cdSyncResult);
    }
    *cdReg0 = bank;
}

int CD_cw(unsigned char cmd, unsigned char *param, unsigned char *result, int async)
{
    CdCommandInfo *meta;
    /* FAKE(asm): source the null CD_sync result from the MIPS zero register. */
    register int zero __asm__("$0");
    int i;
    const char **names;
    int *counts;

    if (cdDebugLevel > 1)
        printf(cdCommandTraceFormat, cdCommandNames[cmd]);
    /* FAKE(asm): keep param in s0 and load both sync arguments independently. */
    __asm__ ("" : "=r"(zero));
    __asm__ ("" : "=r"(param) : "0"(param));
    if (cdCommandInfo.parameterCount[cmd] && !param) {
        if (cdDebugLevel > 0)
            printf(cdCommandMissingParam, cdCommandNames[cmd]);
        return -2;
    }
    CD_sync(0, (u8 *)zero);
    /* Setloc remembers four bytes even though the FIFO uses three. */
    if (cmd == 2)
        for (i = 0; i < 4; i++)
            ((unsigned char *)&cdLastPosition)[i] = param[i];
    if (cmd == 14)
        cdLastMode = *param;

    cdInterruptStatus[0] = 0;
    meta = &cdCommandInfo;
    if (cdCommandInfo.resetsReady[cmd])
        cdInterruptStatus[1] = 0;
    *cdReg0 = 0;
    /* FAKE(asm): select bank zero before computing the FIFO count address. */
    __asm__ volatile("" : : : "memory");
    counts = meta->parameterCount;
    for (i = 0; i < counts[cmd]; i++)
        *cdReg2 = param[i];
    cdLastCommand = cmd;
    *cdReg1 = cmd;
    if (async)
        return 0;

    cdTimeoutFrame = VSync(-1) + 960;
    cdTimeoutPolls = 0;
    cdTimeoutCaller = cdCwName;
    while (!cdInterruptStatus[0]) {
        names = cdCommandNames;
        if (cdCommandTimedOut(names, &cdTimeoutCaller))
            return -1;
        if (CheckCallback())
            cdDrainCommandInterrupts();
    }
    copyResult((char *)result, (unsigned char *)cdSyncResult);
    return cdInterruptStatus[0] == 5 ? -1 : 0;
}

/* Writes four command bytes from a to the CD-ROM parameter registers, with a fixed 0x20 last, and returns 0. */
int CD_vol(unsigned char *a) {
    *cdReg0 = 2;
    *cdReg2 = a[0];
    *cdReg3 = a[1];
    *cdReg0 = 3;
    *cdReg1 = a[2];
    *cdReg2 = a[3];
    *cdReg3 = 0x20;
    return 0;
}

/* CD_flush: acknowledges every pending CD-ROM interrupt, clears the
   recorded statuses and resets the controller's register bank. */
void CD_flush(void) {
    *cdReg0 = 1;
    while (*cdReg3 & 7) {
        *cdReg0 = 1;
        *cdReg3 = 7;
        *cdReg2 = 7;
    }
    cdInterruptStatus[1] = cdInterruptStatus[2] = 0;
    cdInterruptStatus[0] = 2;
    *cdReg0 = 0;
    *cdReg3 = 0;
    *cdCommonDelay = 0x1325;
}

int CD_initvol(void)
{
    unsigned char data[4];

    if (cdSpuRegs[0xDC] == 0) {
        if (cdSpuRegs[0xDD] == 0) {
            cdSpuRegs[0xC0] = 0x3FFF;
            cdSpuRegs[0xC1] = 0x3FFF;
        }
    }
    cdSpuRegs[0xD8] = 0x3FFF;
    cdSpuRegs[0xD9] = 0x3FFF;
    cdSpuRegs[0xD5] = 0xC001;

    data[2] = 0x80;
    data[0] = 0x80;
    data[3] = 0;
    data[1] = 0;

    cdReg0[0] = 2;
    cdReg2[0] = data[0];
    cdReg3[0] = data[1];

    cdReg0[0] = 3;
    cdReg1[0] = data[2];
    cdReg2[0] = data[3];
    cdReg3[0] = 0x20;

    return 0;
}

void CD_initintr(void) {
    cdReadyHandler = 0;
    cdSyncHandler = 0;
    cdStatusExtra = 0;
    cdDriveStatus.word = 0;
    ResetCallback();
    InterruptCallback(2, cdDispatchInterrupts);
}

extern CdBiosDebug cdBiosDebug;
extern const char cdInitPrefix[];
extern const char cdInitAddressFormat[];

static inline int issueInitCommand(u8 command)
{
    /* FAKE(asm): read the hardwired MIPS zero register. The BIOS loads
     * a1, a2 and a3 independently for a command without buffers. */
    register int zero __asm__("$0");
    __asm__ ("" : "=r"(zero));
    return CD_cw(command, (u8 *)zero, (u8 *)zero, zero);
}

int CD_init(void)
{
    puts(cdInitPrefix);
    printf(cdInitAddressFormat, (unsigned int)&cdBiosDebug);
    cdLastCommand = 0;
    cdLastMode = 0;
    cdReadyHandler = 0;
    cdSyncHandler = 0;
    cdStatusExtra = 0;
    cdDriveStatus.word = 0;
    ResetCallback();
    InterruptCallback(2, cdDispatchInterrupts);
    *cdReg0 = 1;
    while ((*cdReg3 & 7) != 0) {
        *cdReg0 = 1;
        *cdReg3 = 7;
        *cdReg2 = 7;
    }
    cdInterruptStatus[2] = 0;
    cdInterruptStatus[1] = cdInterruptStatus[2];
    cdInterruptStatus[0] = 2;
    *cdReg0 = 0;
    *cdReg3 = 0;
    *cdCommonDelay = 0x1325;
    issueInitCommand(1);
    if (cdDriveStatus.word & 0x10) {
        issueInitCommand(1);
    }
    if (issueInitCommand(10) != 0) {
        return -1;
    }
    if (issueInitCommand(12) != 0) {
        return -1;
    }
    {
        /* FAKE(asm): load mode into a0 independently of the null result. */
        register int mode __asm__("$4") = 0;
        __asm__ ("" : "=r"(mode) : "0"(mode));
        if (CD_sync(mode, 0) != 2)
            return -1;
    }
    return 0;
}

static inline int cdDataTimedOut(const char **caller, const char **commands,
                                 volatile unsigned char *intr, const char **interrupts, int limit)
{
    if (VSync(-1) > cdTimeoutFrame || cdTimeoutPolls++ > limit)
        return cdReportTimeout(caller, commands, intr, interrupts);
    return 0;
}

const char cdInitPrefix[] = "CD_init:";
const char cdInitAddressFormat[] = "addr=%08x\n";

/* The assigned name includes twelve trailing zero bytes. */
static const char cdDataSyncName[24] = "CD_datasync";

int CD_datasync(int mode)
{
    int wait = mode;
    int limit;
    const char **commands;

    cdTimeoutFrame = VSync(-1) + 0x3C0;
    limit = 0x3C0000;
    commands = cdCommandNames;
    cdTimeoutPolls = 0;
    cdTimeoutCaller = cdDataSyncName;

    for (;;) {
        if (cdDataTimedOut(&cdTimeoutCaller, commands, cdInterruptStatus, cdInterruptNames, limit))
            return -1;
        if (!(*cdDmaControl & 0x1000000))
            return 0;
        if (wait != 0)
            return 1;
    }
}

int CD_getsector(int a0, int a1)
{
    *cdReg0 = 0;
    *cdReg3 = 0x80;
    *cdRomDelay = 0x20943;
    *cdCommonDelay = 0x1323;
    *cdDmaPriority |= 0x8000;
    *cdDmaAddress = a0;
    *cdDmaBlock = a1 | 0x10000;
    while ((*cdReg0 & 0x40) == 0)
        ;
    *cdDmaControl = 0x11000000;
    while (*cdDmaControl & 0x1000000)
        ;
    *cdCommonDelay = 0x1325;
    return 0;
}

int CD_getsector2(int madr, int bcr)
{
    volatile u32 readback __attribute__((unused));

    *cdReg0 = 0;
    *cdReg3 = 0x80;
    *cdRomDelay = 0x21020843;
    *cdCommonDelay = 0x1325;
    *cdDmaPriority |= 0x8000;
    *cdDmaAddress = madr;
    *cdDmaBlock = bcr | 0x10000;

    while (!(*cdReg0 & 0x40))
        ;

    *cdDmaControl = 0x11400100;
    /* The SDK reads CHCR back once without waiting for completion. */
    readback = *cdDmaControl;

    return 0;
}

void CD_set_test_parmnum(int value) {
    cdCommandInfo.parameterCount[0x19] = value;
}

void cdDispatchInterrupts(void)
{
    int result;
    unsigned char status;
    volatile unsigned char *p;
    volatile unsigned char *prev;

    p = (unsigned char *) &cdInterruptStatus[1];
    prev = p - 1;
    status = *cdReg0 & 3;

    for (;;) {
        result = cdGetInterrupt();
        if (result == 0) {
            break;
        }

        if (result & 4) {
            if (cdReadyHandler != 0) {
                cdReadyHandler(
                    *p, (u_char *)cdReadyResult);
            }
        }

        if (!(result & 2)) {
            continue;
        }
        if (cdSyncHandler == 0) {
            continue;
        }

        cdSyncHandler(
            *prev, (u_char *)cdSyncResult);
    }

    *cdReg0 = status;
}
