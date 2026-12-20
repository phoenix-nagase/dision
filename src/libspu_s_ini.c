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
extern int D_80194860;   /* _spu_EVdma */
void _spu_FiDMA(void);
extern int D_801948C8;   /* _spu_isCalled */

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_s_ini", _SpuInit);

/* One-shot setup: hooks _spu_FiDMA and opens an event stored in D_80194860. */
void SpuStart(void) {
    if (D_801948C8 == 0) {
        D_801948C8 = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        D_80194860 = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(D_80194860);
        ExitCriticalSection();
    }
}
