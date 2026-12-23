#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "psyq/stdio.h"
#include "sdk_internal.h"

unsigned int _spu_FgetRXXa(int i, int shift);
void func_8009FC88(void);   /* _spu_FsetDelayR */
void func_8009FC60(void);   /* _spu_FsetDelayW */
void _spu_FsetPCR(int flag);
void _spu_FsetRXX(int i, unsigned int v, int shr);
extern volatile unsigned short *D_800B47C4;   /* _spu_RXX */
extern volatile unsigned int *D_800B47C8;
extern volatile unsigned int *D_800B47CC;
extern volatile unsigned int *D_800B47D0;
extern volatile unsigned int *D_800B47D8;   /* _spu_delay */
extern int spuAddressShift;
int _spu_Fr(int a, int b);   /* _spu_read */
extern volatile unsigned int *D_800B47D4;   /* _spu_sys_pcr */
int _spu_t(int mode, ...);
extern int spuTransferMode;
extern unsigned short spuTransferStartUnits;
int _spu_Fw(int a, int b);   /* _spu_write */
void func_8009F458(unsigned short *src, unsigned int size);   /* _spu_writeByIO */

extern int D_800B47E4;
extern int D_800B47E8;
extern int D_800B47F0;
extern int D_800B47F4;
extern int spuTransferComplete;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern volatile int D_800B4800;
extern unsigned short D_800B4804[];
extern volatile unsigned short spuRequests[10];
extern int D_800B4814;
void _spu_Fw1ts(void);

const char D_80024A14[] = "SPU:T/O [%s]\n";

int _spu_init(int hot)
{
    int i;
    unsigned int polls;

    *D_800B47D4 |= 0xB0000;
    spuTransferMode = 0;
    D_800B47E4 = 0;
    spuTransferStartUnits = 0;
    D_800B47C4[0xC0] = 0;
    D_800B47C4[0xC1] = 0;
    D_800B47C4[0xD5] = 0;
    _spu_Fw1ts();
    D_800B47C4[0xC0] = 0;
    D_800B47C4[0xC1] = 0;
    polls = 0;
    if ((D_800B47C4[0xD7] & 0x7FF) != 0) {
        for (;;) {
            polls++;
            if (polls >= 0xF01) {
                printf(D_80024A14, "wait (reset)");
                break;
            }
            if ((D_800B47C4[0xD7] & 0x7FF) == 0)
                break;
        }
    }
    i = 0;
    D_800B47E8 = 2;
    spuAddressShift = 3;
    D_800B47F0 = 8;
    D_800B47F4 = 7;
    D_800B47C4[0xD6] = 4;
    D_800B47C4[0xC2] = 0;
    D_800B47C4[0xC3] = 0;
    D_800B47C4[0xC6] = 0xFFFF;
    D_800B47C4[0xC7] = 0xFFFF;
    D_800B47C4[0xCC] = 0;
    D_800B47C4[0xCD] = 0;
    for (; i < 10; i++)
        spuRequests[i] = 0;

    /* Cold start also uploads the initial block and resets all 24 voices. */
    if (hot == 0) {
        volatile unsigned short *q;
        spuTransferStartUnits = 0x200;
        D_800B47C4[0xC8] = 0;
        D_800B47C4[0xC9] = 0;
        D_800B47C4[0xCA] = 0;
        D_800B47C4[0xCB] = 0;
        D_800B47C4[0xD8] = 0;
        D_800B47C4[0xD9] = 0;
        D_800B47C4[0xDA] = 0;
        D_800B47C4[0xDB] = 0;
        func_8009F458(D_800B4804, 0x10);
        q = D_800B47C4;
        for (i = 0; i < 0x18; i++) {
            q[0] = 0;
            q[1] = 0;
            q[2] = 0x3FFF;
            q[3] = 0x200;
            q[4] = 0;
            q[5] = 0;
            q += 8;
        }
        D_800B47C4[0xC4] = 0xFFFF;
        D_800B47C4[0xC5] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    D_800B47C4[0xC6] = 0xFFFF;
    D_800B47C4[0xC7] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    spuTransferComplete = 1;
    D_800B47C4[0xD5] = 0xC000;
    spuTransferCallback = 0;
    D_800B4800 = 0;
    return 0;
}

void func_8009F458(unsigned short *src, unsigned int size)
{
    unsigned short *cursor = src;
    unsigned short saved, control;
    int n, i;
    unsigned int polls;

    saved = D_800B47C4[0xD7] & 0x7FF;
    D_800B47C4[0xD3] = spuTransferStartUnits;
    _spu_Fw1ts();
    if (size != 0) {
        do {
            n = 0x40;
            if (size < 0x41)
                n = size;
            for (i = 0; i < n; i += 2) {
                D_800B47C4[0xD4] = *cursor++;
            }
            control = D_800B47C4[0xD5];
            D_800B47C4[0xD5] = (control & 0xFFCF) | 0x10;
            _spu_Fw1ts();
            polls = 0;
            if (D_800B47C4[0xD7] & 0x400) {
                for (;;) {
                    polls++;
                    if (polls >= 0xF01) {
                        printf(D_80024A14, "wait (wrdy H -> L)");
                        break;
                    }
                    if (!(D_800B47C4[0xD7] & 0x400))
                        break;
                }
            }
            _spu_Fw1ts();
            size -= n;
            _spu_Fw1ts();
        } while (size != 0);
    }
    control = D_800B47C4[0xD5];
    D_800B47C4[0xD5] = control & 0xFFCF;
    polls = 0;
    if ((D_800B47C4[0xD7] & 0x7FF) != saved) {
        for (;;) {
            polls++;
            if (polls >= 0xF01) {
                printf(D_80024A14, "wait (dmaf clear/W)");
                break;
            }
            if ((D_800B47C4[0xD7] & 0x7FF) == saved)
                break;
        }
    }
}

void _spu_FiDMA(void)
{
    unsigned int i;

    if (D_800B4814 == 0)
        _spu_Fw1ts();

    D_800B47C4[0xD5] &= 0xFFCF;

    i = 0;
    while (D_800B47C4[0xD5] & 0x30) {
        i++;
        if (i >= 0xF01)
            break;
    }

    /* Notify exactly once, even if the hardware poll timed out. */
    if (spuTransferCallback)
        spuTransferCallback();
    else
        DeliverEvent(0xF0000009, 0x20);
}

void _spu_Fr_(void *dest, int start, int blocks)
{
    D_800B47C4[0xD3] = start;
    _spu_Fw1ts();
    D_800B47C4[0xD5] |= 0x30;
    _spu_Fw1ts();
    func_8009FC88();
    *D_800B47C8 = (u32)dest;
    *D_800B47CC = ((u32)blocks << 16) | 0x10;
    D_800B4814 = 1;
    *D_800B47D0 = 0x01000200;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libspu_spu", _spu_t);

/* Passes (a, b) to _spu_t in mode 3 after setting the transfer address, or to func_8009F458 when spuTransferMode is set; returns b. */
int _spu_Fw(int a, int b) {
    if (spuTransferMode == 0) {
        _spu_t(2, spuTransferStartUnits << spuAddressShift);
        _spu_t(1);
        _spu_t(3, a, b);
    } else {
        func_8009F458((unsigned short *)a, b);
    }
    return b;
}

int _spu_Fr(int a, int b) {
    _spu_t(2, spuTransferStartUnits << spuAddressShift);
    _spu_t(0);
    _spu_t(3, a, b);
    return b;
}

/* Writes v to SPU register i; with shr set it is first shifted right by spuAddressShift. */
void _spu_FsetRXX(int i, unsigned int v, int shr) {
    if (shr == 0) {
        D_800B47C4[i] = v;
    } else {
        D_800B47C4[i] = v >> spuAddressShift;
    }
}

int _spu_FsetRXXa(int reg, unsigned int addr)
{
    int index = reg;
    unsigned short value;

    if (D_800B47E8 && addr % D_800B47F0) {
        addr += D_800B47F0;
        addr &= ~D_800B47F4;
    }

    value = addr >> spuAddressShift;
    switch (index) {
    case -1:
        return value;
    case -2:
        return addr;
    default:
        D_800B47C4[index] = value;
        return addr;
    }
}

/* Reads SPU register i; unless shift is -1 the value is shifted left by spuAddressShift. */
unsigned int _spu_FgetRXXa(int i, int shift) {
    unsigned short v = D_800B47C4[i];
    if (shift == -1) {
        return v;
    }
    return v << spuAddressShift;
}

/* Selects the transfer mode bits (0x30000 or 0x50000) in the DMA control word. */
void _spu_FsetPCR(int flag) {
    *D_800B47D4 &= 0xFFF8FFFF;
    if (flag) {
        *D_800B47D4 |= 0x30000;
    } else {
        *D_800B47D4 |= 0x50000;
    }
}

/* _spu_FsetDelayW */
void func_8009FC60(void) {
    *D_800B47D8 = (*D_800B47D8 & 0xF0FFFFFF) | 0x20000000;
}

/* _spu_FsetDelayR */
void func_8009FC88(void) {
    *D_800B47D8 = (*D_800B47D8 & 0xF0FFFFFF) | 0x22000000;
}

void _spu_Fw1ts(void)
{
    volatile int i;
    volatile unsigned int a;

    a = 0xD;
    for (i = 0; i < 0x3C; i += 1) {
        a = a * 13;
    }
}
