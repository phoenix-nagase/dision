#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

u32 *DecDCTGetEnv(u32 *arg0);
u32 *DecDCTPutEnv(u32 *a0);
void func_800ACC48(u32 *p, u32 x);   /* MDEC_in */
int func_800ACEA4(char *);
int func_800ACD64(void);   /* MDEC_in_sync */
void func_800ACCD8(int pad, u32 val);   /* MDEC_out */
int func_800ACDF8(void);   /* MDEC_out_sync */
void func_800ACB58(int option);   /* MDEC_reset */
int func_800ACE8C(void);   /* MDEC_status */
extern volatile unsigned int *D_800BBBF8;   /* mdec_control_status_reg */
extern u32 *D_800BBBF4;   /* mdec_cmd_reg */
extern u32 *D_800BBBC8;   /* mdec_dma0_bcr_reg */
extern volatile unsigned int *D_800BBBCC;   /* mdec_dma0_chcr_reg */
extern u32 *D_800BBBC4;   /* mdec_dma0_madr_reg */
extern u32 *D_800BBBD4;   /* mdec_dma1_bcr_reg */
extern volatile unsigned int *D_800BBBD8;   /* mdec_dma1_chcr_reg */
extern u32 *D_800BBBD0;   /* mdec_dma1_madr_reg */
extern u32 *D_800BBBFC;   /* mdec_dpcr_reg */
extern u32 D_800BBAF8[16];   /* mdec_qtab_chroma */
extern u32 D_800BBAB4[1];   /* mdec_qtab_cmd */
extern u32 D_800BBAB8[16];   /* mdec_qtab_luma */
extern u32 D_800BBB38[1];   /* mdec_scale_cmd */
extern u32 D_800BBB3C[32];   /* mdec_scale_tbl */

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
    src = D_800BBAB8;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 16;
    src = D_800BBAF8;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 32;
    src = D_800BBB3C;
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

    dst = D_800BBAB8;
    src = a0;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    dst = D_800BBAF8;
    src = s0 + 16;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    func_800ACC48(D_800BBAB4, 0x20);
    func_800ACC48(D_800BBB38, 0x20);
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

    func_800ACC48(p, *(u16 *)p);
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
        return (*D_800BBBD8 >> 24) & 1;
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
        *D_800BBBF8 = 0x80000000;
        *D_800BBBCC = 0;
        *D_800BBBD8 = 0;
        *D_800BBBF8 = 0x60000000;
        func_800ACC48(D_800BBAB4, 0x20);
        func_800ACC48(D_800BBB38, 0x20);
        break;
    case 1:
        *D_800BBBF8 = 0x80000000;
        *D_800BBBCC = 0;
        *D_800BBBD8 = 0;
        (void)*D_800BBBD8;
        *D_800BBBF8 = 0x60000000;
        break;
    default:
        printf(D_800253C4, option);
        break;
    }
}

/* MDEC_in */
void func_800ACC48(u32 *p, u32 x) {
    func_800ACD64();
    *D_800BBBFC |= 0x88;
    *D_800BBBC4 = (u32)p + 4;
    *D_800BBBC8 = (x >> 5 << 16) | 0x20;
    *D_800BBBF4 = *p;
    *D_800BBBCC = 0x1000201;
}

/* MDEC_out */
void func_800ACCD8(int pad, u32 val)
{
    func_800ACDF8();
    *D_800BBBFC |= 0x88;
    *D_800BBBD8 = 0;
    *D_800BBBD0 = pad;
    *D_800BBBD4 = (val >> 5 << 16) | 0x20;
    *D_800BBBD8 = 0x1000200;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/libpress_libpress", D_800253E0);
extern char D_800253E0[];

int func_800ACD64(void)
{
    volatile int remaining = 0x100000;

    while (*D_800BBBF8 & 0x20000000) {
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

    while (*D_800BBBD8 & 0x1000000) {
        if (--remaining == -1) {
            func_800ACEA4(D_800253F0);
            return -1;
        }
    }
    return 0;
}

/* _status */
int func_800ACE8C(void) {
    return *D_800BBBF8;
}

/* FAKE(section): Keep the final format and its padding in the unit's 20-byte tail. */
static const char D_80025400[20] __attribute__((section(".rodata"))) = "%s timeout:\n";

int func_800ACEA4(char *s)
{
    printf(D_80025400, s);
    *D_800BBBF8 = 0x80000000;
    *D_800BBBCC = 0;
    *D_800BBBD8 = 0;
    (void)*D_800BBBD8;
    *D_800BBBF8 = 0x60000000;
    return 0;
}
