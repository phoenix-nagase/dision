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
extern int spuDmaEvent;
void _spu_FiDMA(void);
extern int spuStarted;   /* _spu_isCalled */

extern int _spu_init(int);
extern void _spu_FsetRXX(int, unsigned int, int);

extern struct SpuReverbState spuReverbState;
extern int spuReverbEnabled;
extern int spuReverbReserved;
extern int spuReverbStartUnits;
extern int spuReverbStarts[10];
extern int spuRequestedTransferMode;
extern int spuTransferMode;
extern unsigned int spuKeyOnMask;
extern volatile int spuRequestMask;
extern volatile unsigned int spuPendingKeys;
extern int spuEnvironment;
extern unsigned short spuCenterNotes[24];

void _SpuInit(int hot)
{
    int i;
    unsigned short center;

    ResetCallback();
    _spu_init(hot);
    center = 0xC000;
    if (hot == 0) {
        for (i = 0x17; i >= 0; i--) {
            spuCenterNotes[i] = center;
        }
    }
    SpuStart();
    spuReverbEnabled = 0;
    spuReverbReserved = 0;
    spuReverbState.mode = 0;
    spuReverbState.left = 0;
    spuReverbState.right = 0;
    spuReverbState.delay = 0;
    spuReverbState.feedback = 0;
    spuReverbStartUnits = spuReverbStarts[0];
    _spu_FsetRXX(0xD1, spuReverbStarts[0], 0);
    spuBlockLimit = 0;
    spuLastBlock = 0;
    spuBlocks = 0;
    spuRequestedTransferMode = 0;
    spuTransferMode = 0;
    spuKeyOnMask = 0;
    spuRequestMask = 0;
    spuPendingKeys = 0;
    spuEnvironment = 0;
}

/* One-shot setup: hooks _spu_FiDMA and opens an event stored in spuDmaEvent. */
void SpuStart(void) {
    if (spuStarted == 0) {
        spuStarted = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        spuDmaEvent = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(spuDmaEvent);
        ExitCriticalSection();
    }
}
