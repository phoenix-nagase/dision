#include "common.h"
#include "mdec_ports.h"
#include "mdec_tables.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

u32 *DecDCTGetEnv(u32 *arg0);
u32 *DecDCTPutEnv(u32 *a0);
void startMdecInputDma(u32 *p, u32 x);   /* MDEC_in */
int func_800ACEA4(char *);
int func_800ACD64(void);   /* MDEC_in_sync */
void func_800ACCD8(int pad, u32 val);   /* MDEC_out */
int func_800ACDF8(void);   /* MDEC_out_sync */
void func_800ACB58(int option);   /* MDEC_reset */
int func_800ACE8C(void);   /* MDEC_status */

void DecDCTReset(int arg)
{
    if (arg == 0) {
        ResetCallback();
    }
    func_800ACB58(arg);
}

u32 *DecDCTGetEnv(u32 *arg0) {
    int i;
    u32 *dst;
    u32 *src;

    dst = arg0;
    src = mdecQuant.luma;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 16;
    src = mdecQuant.chroma;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 32;
    src = mdecScale.coefficients;
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return arg0;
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
   arguments reach func_800ACCD8 untouched, in the same registers. */
void DecDCTout(u_int *pad, int val) {
    func_800ACCD8((int)pad, val);
}

int DecDCTinSync(int a0)
{
    if (a0 != 0) {
        return ((unsigned int)func_800ACE8C() >> 29) & 1;
    }
    return func_800ACD64();
}

int DecDCToutSync(int a0)
{
    if (a0 != 0)
        return (*mdecOutputControl >> 24) & 1;
    return func_800ACDF8();
}

DmaHandler DecDCTinCallback(DmaHandler handler) {
    return DMACallback(0, handler);
}

DmaHandler DecDCToutCallback(DmaHandler handler) {
    return DMACallback(1, handler);
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libpress_libpress", D_800253C4);

extern char D_800253C4[];
extern int printf(const char *, ...);

void func_800ACB58(int option)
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
        printf(D_800253C4, option);
        break;
    }
}

/* MDEC_in */
void startMdecInputDma(u32 *p, u32 x) {
    func_800ACD64();
    *mdecDmaPriority |= 0x88;
    *mdecInputAddress = (u32)p + 4;
    *mdecInputBlock = (x >> 5 << 16) | 0x20;
    *mdecCommand = *p;
    *mdecInputControl = 0x1000201;
}

/* MDEC_out */
void func_800ACCD8(int pad, u32 val)
{
    func_800ACDF8();
    *mdecDmaPriority |= 0x88;
    *mdecOutputControl = 0;
    *mdecOutputAddress = pad;
    *mdecOutputBlock = (val >> 5 << 16) | 0x20;
    *mdecOutputControl = 0x1000200;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libpress_libpress", D_800253E0);
extern char D_800253E0[];

int func_800ACD64(void)
{
    volatile int remaining = 0x100000;

    while (*mdecStatus & 0x20000000) {
        if (--remaining == -1) {
            func_800ACEA4(D_800253E0);
            return -1;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libpress_libpress", D_800253F0);
extern char D_800253F0[];

int func_800ACDF8(void)
{
    volatile int remaining = 0x100000;

    while (*mdecOutputControl & 0x1000000) {
        if (--remaining == -1) {
            func_800ACEA4(D_800253F0);
            return -1;
        }
    }
    return 0;
}

/* _status */
int func_800ACE8C(void) {
    return *mdecStatus;
}

/* FAKE(section): Keep the final format and its padding in the unit's 20-byte tail. */
static const char D_80025400[20] __attribute__((section(".rodata"))) = "%s timeout:\n";

int func_800ACEA4(char *s)
{
    printf(D_80025400, s);
    *mdecStatus = 0x80000000;
    *mdecInputControl = 0;
    *mdecOutputControl = 0;
    (void)*mdecOutputControl;
    *mdecStatus = 0x60000000;
    return 0;
}
