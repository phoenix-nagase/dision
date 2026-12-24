#include "common.h"
#include "psyq/libspu.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void _SpuDataCallback(DmaHandler);
extern int spuDmaEvent;
extern volatile int spuIrqCallback;   /* _spu_IRQCallback */
extern int spuStarted;   /* _spu_isCalled */
extern SpuTransferCallbackProc volatile spuTransferCallback;

/* Undoes SpuStart: clears the hook and closes the event. */
void SpuQuit(void) {
    if (spuStarted == 1) {
        spuStarted = 0;
        EnterCriticalSection();
        spuTransferCallback = 0;
        spuIrqCallback = 0;
        _SpuDataCallback(0);
        CloseEvent(spuDmaEvent);
        DisableEvent(spuDmaEvent);
        ExitCriticalSection();
    }
}
