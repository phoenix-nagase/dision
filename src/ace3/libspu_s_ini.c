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

extern void _spu_init(int);
extern void _spu_FsetRXX(int, unsigned int, int);

struct SpuReverbState {
    int mode;
    short left;
    short right;
    int f8;
    int fC;
};

extern struct SpuReverbState D_800B4768;
extern int D_800B4758;
extern int D_800B475C;
extern int D_800B4760;
extern int spuReverbStarts[10];
extern int D_800B4754;
extern int D_800B47E0;
extern unsigned int D_800B4750;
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
    D_800B4758 = 0;
    D_800B475C = 0;
    D_800B4768.mode = 0;
    D_800B4768.left = 0;
    D_800B4768.right = 0;
    D_800B4768.f8 = 0;
    D_800B4768.fC = 0;
    D_800B4760 = spuReverbStarts[0];
    _spu_FsetRXX(0xD1, spuReverbStarts[0], 0);
    spuBlockLimit = 0;
    spuLastBlock = 0;
    spuBlocks = 0;
    D_800B4754 = 0;
    D_800B47E0 = 0;
    D_800B4750 = 0;
    spuRequestMask = 0;
    spuPendingKeys = 0;
    spuEnvironment = 0;
}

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
