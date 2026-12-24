/* claude-sonnet-5-5, round 5 of 7: 118 word(s) differ (3 of them relocations to the wrong address) */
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

extern volatile unsigned short *spuRegs;
extern int spuAddressShift;
extern unsigned short spuTransferStartUnits;
extern int spuDmaReading;
extern int spuDmaBufferAddress;
extern int spuDmaBlockCount;
extern volatile unsigned int *spuDmaAddressReg;
extern volatile unsigned int *spuDmaBlockReg;
extern volatile unsigned int *spuDmaControlReg;
extern void setSpuReadDelay();
extern void setSpuWriteDelay();

int _spu_t(int a, ...)
{
    unsigned *ap = (unsigned *)&a + 1;
    unsigned i;
    unsigned short m;
    unsigned v;
    volatile unsigned short *p;
    unsigned short t;

    switch (a) {
    case 1:
        p = spuRegs;
        t = spuTransferStartUnits;
        spuDmaReading = 0;
        for (i = 0; p[0xD3] != t; i++) {
            if (i > 0xF00)
                return -2;
        }
        spuRegs[0xD5] = (spuRegs[0xD5] & 0xFFCF) | 0x20;
        return 0;
    case 0:
        p = spuRegs;
        t = spuTransferStartUnits;
        spuDmaReading = 1;
        for (i = 0; p[0xD3] != t; i++) {
            if (i > 0xF00)
                return -2;
        }
        spuRegs[0xD5] |= 0x30;
        return 0;
    case 2:
        v = ap[0] >> spuAddressShift;
        spuTransferStartUnits = v;
        spuRegs[0xD3] = v;
        return 0;
    case 3:
        m = (spuDmaReading == 1) ? 0x30 : 0x20;
        p = spuRegs;
        for (i = 0; (p[0xD5] & 0x30) != m; i++) {
            if (i > 0xF00)
                return -2;
        }
        if (spuDmaReading == 1)
            setSpuReadDelay();
        else
            setSpuWriteDelay();
        ap++;
        spuDmaBufferAddress = ap[-1];
        spuDmaBlockCount = (ap[0] >> 6) + ((ap[0] & 0x3F) != 0);
        *spuDmaAddressReg = spuDmaBufferAddress;
        *spuDmaBlockReg = (spuDmaBlockCount << 16) | 0x10;
        *spuDmaControlReg = (spuDmaReading == 1) ? 0x1000201 : 0x1000200;
        return 0;
    }
    return 0;
}
