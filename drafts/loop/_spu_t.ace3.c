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

extern volatile unsigned short *D_800B47C4;
extern int spuAddressShift;
extern unsigned short spuTransferStartUnits;
extern int D_800B4814;
extern int D_800B4818;
extern int D_800B481C;
extern volatile unsigned int *D_800B47C8;
extern volatile unsigned int *D_800B47CC;
extern volatile unsigned int *D_800B47D0;
extern void func_8009FC88();
extern void func_8009FC60();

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
        p = D_800B47C4;
        t = spuTransferStartUnits;
        D_800B4814 = 0;
        for (i = 0; p[0xD3] != t; i++) {
            if (i > 0xF00)
                return -2;
        }
        D_800B47C4[0xD5] = (D_800B47C4[0xD5] & 0xFFCF) | 0x20;
        return 0;
    case 0:
        p = D_800B47C4;
        t = spuTransferStartUnits;
        D_800B4814 = 1;
        for (i = 0; p[0xD3] != t; i++) {
            if (i > 0xF00)
                return -2;
        }
        D_800B47C4[0xD5] |= 0x30;
        return 0;
    case 2:
        v = ap[0] >> spuAddressShift;
        spuTransferStartUnits = v;
        D_800B47C4[0xD3] = v;
        return 0;
    case 3:
        m = (D_800B4814 == 1) ? 0x30 : 0x20;
        p = D_800B47C4;
        for (i = 0; (p[0xD5] & 0x30) != m; i++) {
            if (i > 0xF00)
                return -2;
        }
        if (D_800B4814 == 1)
            func_8009FC88();
        else
            func_8009FC60();
        ap++;
        D_800B4818 = ap[-1];
        D_800B481C = (ap[0] >> 6) + ((ap[0] & 0x3F) != 0);
        *D_800B47C8 = D_800B4818;
        *D_800B47CC = (D_800B481C << 16) | 0x10;
        *D_800B47D0 = (D_800B4814 == 1) ? 0x1000201 : 0x1000200;
        return 0;
    }
    return 0;
}
