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
void func_800A4B48(void);   /* callback */
extern volatile unsigned int *D_800B6530;   /* cd_com_delay_reg */
extern volatile unsigned int *D_800B6560;   /* cd_dma3_bcr_reg */
extern volatile unsigned int *D_800B6564;   /* cd_dma3_chcr_reg */
extern volatile unsigned int *D_800B655C;   /* cd_dma3_madr_reg */
extern volatile unsigned int *D_800B6558;   /* cd_dpcr_reg */
extern volatile unsigned char D_800B6538[3];   /* cd_intr_status */
extern volatile unsigned char *D_800B6520;   /* cd_reg0 */
extern volatile unsigned char *D_800B6524;   /* cd_reg1 */
extern volatile unsigned char *D_800B6528;   /* cd_reg2 */
extern volatile unsigned char *D_800B652C;   /* cd_reg3 */
extern char cdReadyResult[8];   /* cd_result_ready */
extern char cdSyncResult[8];   /* cd_result_sync */
extern volatile unsigned int *D_800B6554;   /* cd_rom_delay_reg */
extern volatile unsigned short *D_800B6534;   /* cd_spu_regs */
extern int cdParameterCount[32];
extern char cdEndResult[8];
extern int cdAckHasStatus[32], cdWaitsForCompletion[32];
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

    *D_800B6520 = 1;
    intr = *D_800B652C & 7;
    if (!intr)
        return 0;
    while (intr != (*D_800B652C & 7))
        intr = *D_800B652C & 7;
    for (count = 0; count < 8; count++) {
        if (!(*D_800B6520 & 0x20))
            break;
        data[count] = *D_800B6524;
    }
    for (i = count; i < 8; i++)
        data[i] = 0;
    *D_800B6520 = 1;
    *D_800B652C = 7;
    *D_800B6528 = 7;

    if (intr != 3 || cdAckHasStatus[cdLastCommand]) {
        if (!(cdDriveStatus.word & 0x10) && (data[0] & 0x10))
            cdLidOpenCount++;
        cdDriveStatus.word = data[0];
        cdStatusExtra = data[1];
        error = cdDriveStatus.word & 0x1d;
    }
    if (intr == 5) {
        if (cdDebugLevel > 2)
            printf("DiskError: ");
        if (cdDebugLevel > 2)
            printf("com=%s,code=(%02x:%02x)\n", cdCommandNames[cdLastCommand], cdDriveStatus.word, cdStatusExtra);
    }
    switch (intr) {
    case 3:
        if (error) {
            D_800B6538[0] = 5;
            copyResult(cdSyncResult, data);
            return 2;
        }
        if (cdWaitsForCompletion[cdLastCommand]) {
            D_800B6538[0] = 3;
            copyResult(cdSyncResult, data);
            return 1;
        }
        D_800B6538[0] = 2;
        copyResult(cdSyncResult, data);
        return 2;
    case 2:
        D_800B6538[0] = error ? 5 : 2;
        copyResult(cdSyncResult, data);
        return 2;
    case 1:
        if (error && count == 1)
            error = 0;
        D_800B6538[1] = error ? 5 : 1;
        copyResult(cdReadyResult, data);
        *D_800B6520 = 0;
        *D_800B652C = 0;
        return 4;
    case 4:
        D_800B6538[1] = D_800B6538[2] = 4;
        copyResult(cdEndResult, data);
        copyResult(cdReadyResult, data);
        return 4;
    case 5:
        D_800B6538[0] = D_800B6538[1] = 5;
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

/* Keep the diagnostics together before the assembly switches to text. */
const char D_80024D88[] = "CD_sync";
const char D_80024D90[] = "CD_ready";
const char D_80024D9C[] = "%s...\n";
const char D_80024DA4[] = "%s: no param\n";
const char D_80024DB4[] = "CD_cw";

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_bios", CD_sync);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_bios", CD_ready);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_bios", CD_cw);

/* Writes four command bytes from a to the CD-ROM parameter registers, with a fixed 0x20 last, and returns 0. */
int CD_vol(unsigned char *a) {
    *D_800B6520 = 2;
    *D_800B6528 = a[0];
    *D_800B652C = a[1];
    *D_800B6520 = 3;
    *D_800B6524 = a[2];
    *D_800B6528 = a[3];
    *D_800B652C = 0x20;
    return 0;
}

/* CD_flush: acknowledges every pending CD-ROM interrupt, clears the
   recorded statuses and resets the controller's register bank. */
void CD_flush(void) {
    *D_800B6520 = 1;
    while (*D_800B652C & 7) {
        *D_800B6520 = 1;
        *D_800B652C = 7;
        *D_800B6528 = 7;
    }
    D_800B6538[1] = D_800B6538[2] = 0;
    D_800B6538[0] = 2;
    *D_800B6520 = 0;
    *D_800B652C = 0;
    *D_800B6530 = 0x1325;
}

int CD_initvol(void)
{
    unsigned char data[4];

    if (D_800B6534[0xDC] == 0) {
        if (D_800B6534[0xDD] == 0) {
            D_800B6534[0xC0] = 0x3FFF;
            D_800B6534[0xC1] = 0x3FFF;
        }
    }
    D_800B6534[0xD8] = 0x3FFF;
    D_800B6534[0xD9] = 0x3FFF;
    D_800B6534[0xD5] = 0xC001;

    data[2] = 0x80;
    data[0] = 0x80;
    data[3] = 0;
    data[1] = 0;

    D_800B6520[0] = 2;
    D_800B6528[0] = data[0];
    D_800B652C[0] = data[1];

    D_800B6520[0] = 3;
    D_800B6524[0] = data[2];
    D_800B6528[0] = data[3];
    D_800B652C[0] = 0x20;

    return 0;
}

void CD_initintr(void) {
    cdReadyHandler = 0;
    cdSyncHandler = 0;
    cdStatusExtra = 0;
    cdDriveStatus.word = 0;
    ResetCallback();
    InterruptCallback(2, func_800A4B48);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_bios", CD_init);

static inline int cdDataTimedOut(const char **caller, const char **commands,
                                 volatile unsigned char *intr, const char **interrupts, int limit)
{
    if (VSync(-1) > cdTimeoutFrame || cdTimeoutPolls++ > limit)
        return cdReportTimeout(caller, commands, intr, interrupts);
    return 0;
}

const char D_80024DF4[] = "CD_init:";
const char D_80024E00[] = "addr=%08x\n";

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
        if (cdDataTimedOut(&cdTimeoutCaller, commands, D_800B6538, cdInterruptNames, limit))
            return -1;
        if (!(*D_800B6564 & 0x1000000))
            return 0;
        if (wait != 0)
            return 1;
    }
}

int CD_getsector(int a0, int a1)
{
    *D_800B6520 = 0;
    *D_800B652C = 0x80;
    *D_800B6554 = 0x20943;
    *D_800B6530 = 0x1323;
    *D_800B6558 |= 0x8000;
    *D_800B655C = a0;
    *D_800B6560 = a1 | 0x10000;
    while ((*D_800B6520 & 0x40) == 0)
        ;
    *D_800B6564 = 0x11000000;
    while (*D_800B6564 & 0x1000000)
        ;
    *D_800B6530 = 0x1325;
    return 0;
}

int CD_getsector2(int madr, int bcr)
{
    volatile u32 readback __attribute__((unused));

    *D_800B6520 = 0;
    *D_800B652C = 0x80;
    *D_800B6554 = 0x21020843;
    *D_800B6530 = 0x1325;
    *D_800B6558 |= 0x8000;
    *D_800B655C = madr;
    *D_800B6560 = bcr | 0x10000;

    while (!(*D_800B6520 & 0x40))
        ;

    *D_800B6564 = 0x11400100;
    /* The SDK reads CHCR back once without waiting for completion. */
    readback = *D_800B6564;

    return 0;
}

void CD_set_test_parmnum(int value) {
    cdParameterCount[0x19] = value;
}

/* callback */
void func_800A4B48(void)
{
    int result;
    unsigned char status;
    volatile unsigned char *p;
    volatile unsigned char *prev;

    p = (unsigned char *) &D_800B6538[1];
    prev = p - 1;
    status = *D_800B6520 & 3;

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

    *D_800B6520 = status;
}
