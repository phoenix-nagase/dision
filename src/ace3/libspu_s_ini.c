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

void _SpuDataCallback(DmaHandler);
extern int D_800B474C;   /* _spu_EVdma */
void _spu_FiDMA(void);
extern int D_800B47B4;   /* _spu_isCalled */

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libspu_s_ini", _SpuInit);

/* One-shot setup: hooks _spu_FiDMA and opens an event stored in D_800B474C. */
void SpuStart(void) {
    if (D_800B47B4 == 0) {
        D_800B47B4 = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        D_800B474C = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(D_800B474C);
        ExitCriticalSection();
    }
}
