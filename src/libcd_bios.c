#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"
#include "sdk_internal.h"

extern int D_801931B4;   /* CD_cbready */
extern int D_801931B0;   /* CD_cbsync */
int CD_getsector(int a0, int a1);
void CD_initintr(void);
int CD_initvol(void);
void CD_set_test_parmnum(int value);
extern WordByte D_801931BC;   /* CD_status */
extern int D_801931C0;   /* CD_status1 */
int CD_vol(unsigned char *a);
void func_8012B3D0(void);   /* callback */
extern volatile unsigned int *D_80193484;   /* cd_com_delay_reg */
extern volatile unsigned int *D_801934B4;   /* cd_dma3_bcr_reg */
extern volatile unsigned int *D_801934B8;   /* cd_dma3_chcr_reg */
extern volatile unsigned int *D_801934B0;   /* cd_dma3_madr_reg */
extern volatile unsigned int *D_801934AC;   /* cd_dpcr_reg */
extern volatile unsigned char D_8019348C[3];   /* cd_intr_status */
extern volatile unsigned char *D_80193474;   /* cd_reg0 */
extern volatile unsigned char *D_80193478;   /* cd_reg1 */
extern volatile unsigned char *D_8019347C;   /* cd_reg2 */
extern volatile unsigned char *D_80193480;   /* cd_reg3 */
extern char cdReadyResult[8];   /* cd_result_ready */
extern char cdSyncResult[8];   /* cd_result_sync */
extern volatile unsigned int *D_801934A8;   /* cd_rom_delay_reg */
extern volatile unsigned short *D_80193488;   /* cd_spu_regs */
extern int cdParameterCount[32];
extern int D_801931B8;
extern int D_801931C4;
extern unsigned char D_801931CD;
extern char cdEndResult[8];
extern int cdAckHasStatus[32], cdWaitsForCompletion[32];
extern char *cdCommandNames[32];
extern char *cdInterruptNames[8];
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

    *D_80193474 = 1;
    intr = *D_80193480 & 7;
    if (!intr)
        return 0;
    while (intr != (*D_80193480 & 7))
        intr = *D_80193480 & 7;
    for (count = 0; count < 8; count++) {
        if (!(*D_80193474 & 0x20))
            break;
        data[count] = *D_80193478;
    }
    for (i = count; i < 8; i++)
        data[i] = 0;
    *D_80193474 = 1;
    *D_80193480 = 7;
    *D_8019347C = 7;

    if (intr != 3 || cdAckHasStatus[D_801931CD]) {
        if (!(D_801931BC.word & 0x10) && (data[0] & 0x10))
            D_801931C4++;
        D_801931BC.word = data[0];
        D_801931C0 = data[1];
        error = D_801931BC.word & 0x1d;
    }
    if (intr == 5) {
        if (D_801931B8 > 0)
            printf("DiskError: ");
        if (D_801931B8 > 0)
            printf("com=%s,code=(%02x:%02x)\n", cdCommandNames[D_801931CD], D_801931BC.word, D_801931C0);
    }
    switch (intr) {
    case 3:
        if (error) {
            D_8019348C[0] = 5;
            copyResult(cdSyncResult, data);
            return 2;
        }
        if (cdWaitsForCompletion[D_801931CD]) {
            D_8019348C[0] = 3;
            copyResult(cdSyncResult, data);
            return 1;
        }
        D_8019348C[0] = 2;
        copyResult(cdSyncResult, data);
        return 2;
    case 2:
        D_8019348C[0] = error ? 5 : 2;
        copyResult(cdSyncResult, data);
        return 2;
    case 1:
        if (error && count == 1)
            error = 0;
        D_8019348C[1] = error ? 5 : 1;
        copyResult(cdReadyResult, data);
        *D_80193474 = 0;
        *D_80193480 = 0;
        return 4;
    case 4:
        D_8019348C[1] = D_8019348C[2] = 4;
        copyResult(cdEndResult, data);
        copyResult(cdReadyResult, data);
        return 4;
    case 5:
        D_8019348C[0] = D_8019348C[1] = 5;
        copyResult(cdSyncResult, data);
        copyResult(cdReadyResult, data);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
}

static inline int cdReportTimeout(const char **caller, char **commands,
                                  volatile unsigned char *intr, char **interrupts)
{
    int sync, ready;
    char *readyName;

    puts(cdTimeoutMessage);
    sync = intr[0];
    ready = intr[1];
    readyName = interrupts[ready];
    printf(cdTimeoutState, *caller, commands[D_801931CD], interrupts[sync], readyName);
    CD_flush();
    return -1;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_sync);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_ready);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_cw);

/* Writes four command bytes from a to the CD-ROM parameter registers, with a fixed 0x20 last, and returns 0. */
int CD_vol(unsigned char *a) {
    *D_80193474 = 2;
    *D_8019347C = a[0];
    *D_80193480 = a[1];
    *D_80193474 = 3;
    *D_80193478 = a[2];
    *D_8019347C = a[3];
    *D_80193480 = 0x20;
    return 0;
}

/* CD_flush: acknowledges every pending CD-ROM interrupt, clears the
   recorded statuses and resets the controller's register bank. */
void CD_flush(void) {
    *D_80193474 = 1;
    while (*D_80193480 & 7) {
        *D_80193474 = 1;
        *D_80193480 = 7;
        *D_8019347C = 7;
    }
    D_8019348C[1] = D_8019348C[2] = 0;
    D_8019348C[0] = 2;
    *D_80193474 = 0;
    *D_80193480 = 0;
    *D_80193484 = 0x1325;
}

int CD_initvol(void)
{
    unsigned char data[4];

    if (D_80193488[0xDC] == 0) {
        if (D_80193488[0xDD] == 0) {
            D_80193488[0xC0] = 0x3FFF;
            D_80193488[0xC1] = 0x3FFF;
        }
    }
    D_80193488[0xD8] = 0x3FFF;
    D_80193488[0xD9] = 0x3FFF;
    D_80193488[0xD5] = 0xC001;

    data[2] = 0x80;
    data[0] = 0x80;
    data[3] = 0;
    data[1] = 0;

    D_80193474[0] = 2;
    D_8019347C[0] = data[0];
    D_80193480[0] = data[1];

    D_80193474[0] = 3;
    D_80193478[0] = data[2];
    D_8019347C[0] = data[3];
    D_80193480[0] = 0x20;

    return 0;
}

void CD_initintr(void) {
    D_801931B4 = 0;
    D_801931B0 = 0;
    D_801931C0 = 0;
    D_801931BC.word = 0;
    ResetCallback();
    InterruptCallback(2, func_8012B3D0);
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_init);

static inline int cdDataTimedOut(const char **caller, char **commands,
                                 volatile unsigned char *intr, char **interrupts, int limit)
{
    if (VSync(-1) > cdTimeoutFrame || cdTimeoutPolls++ > limit)
        return cdReportTimeout(caller, commands, intr, interrupts);
    return 0;
}

/* The assigned name includes twelve trailing zero bytes. */
static const char cdDataSyncName[24] = "CD_datasync";

int CD_datasync(int mode)
{
    int wait = mode;
    int limit;
    char **commands;

    cdTimeoutFrame = VSync(-1) + 0x3C0;
    limit = 0x3C0000;
    commands = cdCommandNames;
    cdTimeoutPolls = 0;
    cdTimeoutCaller = cdDataSyncName;

    for (;;) {
        if (cdDataTimedOut(&cdTimeoutCaller, commands, D_8019348C, cdInterruptNames, limit))
            return -1;
        if (!(*D_801934B8 & 0x1000000))
            return 0;
        if (wait != 0)
            return 1;
    }
}

int CD_getsector(int a0, int a1)
{
    *D_80193474 = 0;
    *D_80193480 = 0x80;
    *D_801934A8 = 0x20943;
    *D_80193484 = 0x1323;
    *D_801934AC |= 0x8000;
    *D_801934B0 = a0;
    *D_801934B4 = a1 | 0x10000;
    while ((*D_80193474 & 0x40) == 0)
        ;
    *D_801934B8 = 0x11000000;
    while (*D_801934B8 & 0x1000000)
        ;
    *D_80193484 = 0x1325;
    return 0;
}

int CD_getsector2(int madr, int bcr)
{
    volatile u32 readback __attribute__((unused));

    *D_80193474 = 0;
    *D_80193480 = 0x80;
    *D_801934A8 = 0x21020843;
    *D_80193484 = 0x1325;
    *D_801934AC |= 0x8000;
    *D_801934B0 = madr;
    *D_801934B4 = bcr | 0x10000;

    while (!(*D_80193474 & 0x40))
        ;

    *D_801934B8 = 0x11400100;
    /* The SDK reads CHCR back once without waiting for completion. */
    readback = *D_801934B8;

    return 0;
}

void CD_set_test_parmnum(int value) {
    cdParameterCount[0x19] = value;
}

/* callback */
void func_8012B3D0(void)
{
    int result;
    unsigned char status;
    volatile unsigned char *p;
    volatile unsigned char *prev;

    p = (unsigned char *) &D_8019348C[1];
    prev = p - 1;
    status = *D_80193474 & 3;

    for (;;) {
        result = cdGetInterrupt();
        if (result == 0) {
            break;
        }

        if (result & 4) {
            if (D_801931B4 != 0) {
                ((void (*)(unsigned char, char *))D_801931B4)(
                    *p, cdReadyResult);
            }
        }

        if (!(result & 2)) {
            continue;
        }
        if (D_801931B0 == 0) {
            continue;
        }

        ((void (*)(unsigned char, char *))D_801931B0)(
            *prev, cdSyncResult);
    }

    *D_80193474 = status;
}
