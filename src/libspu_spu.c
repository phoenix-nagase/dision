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
#include "spu_transfer.h"

unsigned int _spu_FgetRXXa(int i, int shift);
void setSpuReadDelay(void);   /* _spu_FsetDelayR */
void setSpuWriteDelay(void);   /* _spu_FsetDelayW */
void _spu_FsetPCR(int flag);
void _spu_FsetRXX(int i, unsigned int v, int shr);
extern volatile unsigned short *spuRegs;   /* _spu_RXX */
extern volatile unsigned int *spuDmaAddressReg;
extern volatile unsigned int *spuDmaBlockReg;
extern volatile unsigned int *spuDmaControlReg;
extern volatile unsigned int *spuBusDelay;   /* _spu_delay */
extern int spuAddressShift;
int _spu_Fr(int a, int b);   /* _spu_read */
extern volatile unsigned int *spuDmaPriority;   /* _spu_sys_pcr */
extern int spuTransferMode;
extern unsigned short spuTransferStartUnits;
int _spu_Fw(int a, int b);   /* _spu_write */
void writeSpuFifo(unsigned short *src, unsigned int size);   /* _spu_writeByIO */

extern int D_801948F8;
extern int spuAddressMode;
extern int spuAddressUnitBytes;
extern int spuAddressMask;
extern int spuTransferComplete;
extern SpuTransferCallbackProc volatile spuTransferCallback;
extern volatile int spuIrqCallback;
extern unsigned short spuInitBlock[];
extern volatile unsigned short spuRequests[10];
extern int spuDmaReading;
extern unsigned int spuDmaBufferAddress;
extern unsigned int spuDmaBlockCount;
void _spu_Fw1ts(void);

const char spuTimeoutFormat[] = "SPU:T/O [%s]\n";

int _spu_init(int hot)
{
    int i;
    unsigned int polls;

    *spuDmaPriority |= 0xB0000;
    spuTransferMode = 0;
    D_801948F8 = 0;
    spuTransferStartUnits = 0;
    spuRegs[0xC0] = 0;
    spuRegs[0xC1] = 0;
    spuRegs[0xD5] = 0;
    _spu_Fw1ts();
    spuRegs[0xC0] = 0;
    spuRegs[0xC1] = 0;
    polls = 0;
    if ((spuRegs[0xD7] & 0x7FF) != 0) {
        for (;;) {
            polls++;
            if (polls >= 0xF01) {
                printf(spuTimeoutFormat, "wait (reset)");
                break;
            }
            if ((spuRegs[0xD7] & 0x7FF) == 0)
                break;
        }
    }
    i = 0;
    spuAddressMode = 2;
    spuAddressShift = 3;
    spuAddressUnitBytes = 8;
    spuAddressMask = 7;
    spuRegs[0xD6] = 4;
    spuRegs[0xC2] = 0;
    spuRegs[0xC3] = 0;
    spuRegs[0xC6] = 0xFFFF;
    spuRegs[0xC7] = 0xFFFF;
    spuRegs[0xCC] = 0;
    spuRegs[0xCD] = 0;
    for (; i < 10; i++)
        spuRequests[i] = 0;

    /* Cold start also uploads the initial block and resets all 24 voices. */
    if (hot == 0) {
        volatile unsigned short *q;
        spuTransferStartUnits = 0x200;
        spuRegs[0xC8] = 0;
        spuRegs[0xC9] = 0;
        spuRegs[0xCA] = 0;
        spuRegs[0xCB] = 0;
        spuRegs[0xD8] = 0;
        spuRegs[0xD9] = 0;
        spuRegs[0xDA] = 0;
        spuRegs[0xDB] = 0;
        writeSpuFifo(spuInitBlock, 0x10);
        q = spuRegs;
        for (i = 0; i < 0x18; i++) {
            q[0] = 0;
            q[1] = 0;
            q[2] = 0x3FFF;
            q[3] = 0x200;
            q[4] = 0;
            q[5] = 0;
            q += 8;
        }
        spuRegs[0xC4] = 0xFFFF;
        spuRegs[0xC5] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    spuRegs[0xC6] = 0xFFFF;
    spuRegs[0xC7] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    spuTransferComplete = 1;
    spuRegs[0xD5] = 0xC000;
    spuTransferCallback = 0;
    spuIrqCallback = 0;
    return 0;
}

void writeSpuFifo(unsigned short *src, unsigned int size)
{
    unsigned short *cursor = src;
    unsigned short saved, control;
    int n, i;
    unsigned int polls;

    saved = spuRegs[0xD7] & 0x7FF;
    spuRegs[0xD3] = spuTransferStartUnits;
    _spu_Fw1ts();
    if (size != 0) {
        do {
            n = 0x40;
            if (size < 0x41)
                n = size;
            for (i = 0; i < n; i += 2) {
                spuRegs[0xD4] = *cursor++;
            }
            control = spuRegs[0xD5];
            spuRegs[0xD5] = (control & 0xFFCF) | 0x10;
            _spu_Fw1ts();
            polls = 0;
            if (spuRegs[0xD7] & 0x400) {
                for (;;) {
                    polls++;
                    if (polls >= 0xF01) {
                        printf(spuTimeoutFormat, "wait (wrdy H -> L)");
                        break;
                    }
                    if (!(spuRegs[0xD7] & 0x400))
                        break;
                }
            }
            _spu_Fw1ts();
            size -= n;
            _spu_Fw1ts();
        } while (size != 0);
    }
    control = spuRegs[0xD5];
    spuRegs[0xD5] = control & 0xFFCF;
    polls = 0;
    if ((spuRegs[0xD7] & 0x7FF) != saved) {
        for (;;) {
            polls++;
            if (polls >= 0xF01) {
                printf(spuTimeoutFormat, "wait (dmaf clear/W)");
                break;
            }
            if ((spuRegs[0xD7] & 0x7FF) == saved)
                break;
        }
    }
}

void _spu_FiDMA(void)
{
    unsigned int i;

    if (spuDmaReading == 0)
        _spu_Fw1ts();

    spuRegs[0xD5] &= 0xFFCF;

    i = 0;
    while (spuRegs[0xD5] & 0x30) {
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
    spuRegs[0xD3] = start;
    _spu_Fw1ts();
    spuRegs[0xD5] |= 0x30;
    _spu_Fw1ts();
    setSpuReadDelay();
    *spuDmaAddressReg = (u32)dest;
    *spuDmaBlockReg = ((u32)blocks << 16) | 0x10;
    spuDmaReading = 1;
    *spuDmaControlReg = 0x01000200;
}

int _spu_t(int mode, ...)
{
    SpuArgs ap;
    unsigned int polls;
    unsigned short transferBits;
    unsigned int arg, command;

    SPU_START(ap, mode);
    switch (mode) {
    case 2:
        arg = SPU_ARG(ap);
        spuTransferStartUnits = arg >> spuAddressShift;
        spuRegs[0xD3] = spuTransferStartUnits;
        break;
    case 1:
        spuDmaReading = 0;
        polls = 0;
        while (spuRegs[0xD3] != spuTransferStartUnits) {
            if (++polls > 0xF00) {
                SPU_END(ap);
                return -2;
            }
        }
        spuRegs[0xD5] = (spuRegs[0xD5] & 0xFFCF) | 0x20;
        break;
    case 0:
        spuDmaReading = 1;
        polls = 0;
        while (spuRegs[0xD3] != spuTransferStartUnits) {
            if (++polls > 0xF00) {
                SPU_END(ap);
                return -2;
            }
        }
        spuRegs[0xD5] |= 0x30;
        break;
    case 3:
        transferBits = (spuDmaReading == 1) ? 0x30 : 0x20;
        polls = 0;
        while ((spuRegs[0xD5] & 0x30) != transferBits) {
            if (++polls > 0xF00) {
                SPU_END(ap);
                return -2;
            }
        }
        if (spuDmaReading == 1)
            setSpuReadDelay();
        else
            setSpuWriteDelay();

        arg = SPU_ARG(ap);
        spuDmaBufferAddress = arg;
        arg = SPU_ARG(ap);
        spuDmaBlockCount = arg / 64 + (arg % 64 != 0);

        *spuDmaAddressReg = spuDmaBufferAddress;
        *spuDmaBlockReg = (spuDmaBlockCount << 16) | 0x10;
        if (spuDmaReading == 1)
            command = 0x01000200;
        else
            command = 0x01000201;
        *spuDmaControlReg = command;
        break;
    }
    SPU_END(ap);
    return 0;
}

/* Passes (a, b) to _spu_t in mode 3 after setting the transfer address, or to writeSpuFifo when spuTransferMode is set; returns b. */
int _spu_Fw(int a, int b) {
    if (spuTransferMode == 0) {
        _spu_t(2, (unsigned int)spuTransferStartUnits << spuAddressShift);
        _spu_t(1);
        _spu_t(3, (unsigned int)a, (unsigned int)b);
    } else {
        writeSpuFifo((unsigned short *)a, b);
    }
    return b;
}

int _spu_Fr(int a, int b) {
    _spu_t(2, (unsigned int)spuTransferStartUnits << spuAddressShift);
    _spu_t(0);
    _spu_t(3, (unsigned int)a, (unsigned int)b);
    return b;
}

/* Writes v to SPU register i; with shr set it is first shifted right by spuAddressShift. */
void _spu_FsetRXX(int i, unsigned int v, int shr) {
    if (shr == 0) {
        spuRegs[i] = v;
    } else {
        spuRegs[i] = v >> spuAddressShift;
    }
}

int _spu_FsetRXXa(int reg, unsigned int addr)
{
    int index = reg;
    unsigned short value;

    if (spuAddressMode && addr % spuAddressUnitBytes) {
        addr += spuAddressUnitBytes;
        addr &= ~spuAddressMask;
    }

    value = addr >> spuAddressShift;
    switch (index) {
    case -1:
        return value;
    case -2:
        return addr;
    default:
        spuRegs[index] = value;
        return addr;
    }
}

/* Reads SPU register i; unless shift is -1 the value is shifted left by spuAddressShift. */
unsigned int _spu_FgetRXXa(int i, int shift) {
    unsigned short v = spuRegs[i];
    if (shift == -1) {
        return v;
    }
    return v << spuAddressShift;
}

/* Selects the transfer mode bits (0x30000 or 0x50000) in the DMA control word. */
void _spu_FsetPCR(int flag) {
    *spuDmaPriority &= 0xFFF8FFFF;
    if (flag) {
        *spuDmaPriority |= 0x30000;
    } else {
        *spuDmaPriority |= 0x50000;
    }
}

/* _spu_FsetDelayW */
void setSpuWriteDelay(void) {
    *spuBusDelay = (*spuBusDelay & 0xF0FFFFFF) | 0x20000000;
}

void setSpuReadDelay(void) {
    *spuBusDelay = (*spuBusDelay & 0xF0FFFFFF) | 0x22000000;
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
