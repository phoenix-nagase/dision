#include "common.h"
#include "psyq/libspu.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void _SpuDataCallback(DmaHandler);
extern int D_800B474C;   /* _spu_EVdma */
extern volatile int D_800B4800;   /* _spu_IRQCallback */
extern int D_800B47B4;   /* _spu_isCalled */
extern SpuTransferCallbackProc volatile D_800B47FC;   /* _spu_transferCallback */

/* Undoes SpuStart: clears the hook and closes the event. */
void SpuQuit(void) {
    if (D_800B47B4 == 1) {
        D_800B47B4 = 0;
        EnterCriticalSection();
        D_800B47FC = 0;
        D_800B4800 = 0;
        _SpuDataCallback(0);
        CloseEvent(D_800B474C);
        DisableEvent(D_800B474C);
        ExitCriticalSection();
    }
}
