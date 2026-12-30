#include "common.h"
#include "mdec_ports.h"
#include "mdec_tables.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

u32 *DecDCTGetEnv(u32 *environment);
u32 *DecDCTPutEnv(u32 *a0);
void startMdecInputDma(u32 *p, u32 x);   /* MDEC_in */
int resetMdecOnTimeout(const char *);
int waitForMdecInput(void);   /* MDEC_in_sync */
void startMdecOutputDma(int pad, u32 val);   /* MDEC_out */
int waitForMdecOutput(void);   /* MDEC_out_sync */
void resetMdec(int option);   /* MDEC_reset */
int readMdecStatus(void);   /* MDEC_status */

void DecDCTReset(int arg)
{
    if (arg == 0) {
        ResetCallback();
    }
    resetMdec(arg);
}

u32 *DecDCTGetEnv(u32 *environment) {
    int i;
    u32 *dst;
    u32 *src;

    dst = environment;
    src = mdecQuant.luma;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = environment + 16;
    src = mdecQuant.chroma;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = environment + 32;
    src = mdecScale.coefficients;
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return environment;
}

u32 *DecDCTPutEnv(u32 *a0)
{
    u32 *s0;
    u32 *src;
    u32 *dst;
    int i;

    s0 = a0;

    dst = mdecQuant.luma;
    src = a0;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    dst = mdecQuant.chroma;
    src = s0 + 16;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    startMdecInputDma(&mdecQuant.command, 0x20);
    startMdecInputDma(&mdecScale.command, 0x20);
    return s0;
}

void DecDCTin(u_int *p, int flags)
{
    if (flags & 1) {
        *p = *p & 0xF7FFFFFF;
    } else {
        *p = *p | 0x08000000;
    }

    if (flags & 2) {
        *p = *p | 0x02000000;
    } else {
        *p = *p & 0xFDFFFFFF;
    }

    startMdecInputDma(p, *(u16 *)p);
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   arguments reach startMdecOutputDma untouched, in the same registers. */
void DecDCTout(u_int *pad, int val) {
    startMdecOutputDma((int)pad, val);
}

int DecDCTinSync(int a0)
{
    if (a0 != 0) {
        return ((unsigned int)readMdecStatus() >> 29) & 1;
    }
    return waitForMdecInput();
}

int DecDCToutSync(int a0)
{
    if (a0 != 0)
        return (*mdecOutputControl >> 24) & 1;
    return waitForMdecOutput();
}

DmaHandler DecDCTinCallback(DmaHandler handler) {
    return DMACallback(0, handler);
}

DmaHandler DecDCToutCallback(DmaHandler handler) {
    return DMACallback(1, handler);
}

/* FAKE(section): Keep the MDEC diagnostic pool in .rodata in source order. */
#define MDEC_STRING __attribute__((section(".rodata"), aligned(4)))
const char mdecBadOptionFormat[] MDEC_STRING = "MDEC_rest:bad option(%d)\n";

extern int printf(const char *, ...);

void resetMdec(int option)
{
    switch (option) {
    case 0:
        *mdecStatus = 0x80000000;
        *mdecInputControl = 0;
        *mdecOutputControl = 0;
        *mdecStatus = 0x60000000;
        startMdecInputDma(&mdecQuant.command, 0x20);
        startMdecInputDma(&mdecScale.command, 0x20);
        break;
    case 1:
        *mdecStatus = 0x80000000;
        *mdecInputControl = 0;
        *mdecOutputControl = 0;
        (void)*mdecOutputControl;
        *mdecStatus = 0x60000000;
        break;
    default:
        printf(mdecBadOptionFormat, option);
        break;
    }
}

/* MDEC_in */
void startMdecInputDma(u32 *p, u32 x) {
    waitForMdecInput();
    *mdecDmaPriority |= 0x88;
    *mdecInputAddress = (u32)p + 4;
    *mdecInputBlock = (x >> 5 << 16) | 0x20;
    *mdecCommand = *p;
    *mdecInputControl = 0x1000201;
}

/* MDEC_out */
void startMdecOutputDma(int pad, u32 val)
{
    waitForMdecOutput();
    *mdecDmaPriority |= 0x88;
    *mdecOutputControl = 0;
    *mdecOutputAddress = pad;
    *mdecOutputBlock = (val >> 5 << 16) | 0x20;
    *mdecOutputControl = 0x1000200;
}

const char mdecInputSyncName[] MDEC_STRING = "MDEC_in_sync";

int waitForMdecInput(void)
{
    volatile int remaining = 0x100000;

    while (*mdecStatus & 0x20000000) {
        if (--remaining == -1) {
            resetMdecOnTimeout(mdecInputSyncName);
            return -1;
        }
    }
    return 0;
}

const char mdecOutputSyncName[] MDEC_STRING = "MDEC_out_sync";

int waitForMdecOutput(void)
{
    volatile int remaining = 0x100000;

    while (*mdecOutputControl & 0x1000000) {
        if (--remaining == -1) {
            resetMdecOnTimeout(mdecOutputSyncName);
            return -1;
        }
    }
    return 0;
}

/* _status */
int readMdecStatus(void) {
    return *mdecStatus;
}

static const char mdecTimeoutFormat[20] MDEC_STRING = "%s timeout:\n";

#undef MDEC_STRING

int resetMdecOnTimeout(const char *s)
{
    printf(mdecTimeoutFormat, s);
    *mdecStatus = 0x80000000;
    *mdecInputControl = 0;
    *mdecOutputControl = 0;
    (void)*mdecOutputControl;
    *mdecStatus = 0x60000000;
    return 0;
}
