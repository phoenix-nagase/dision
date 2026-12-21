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

extern void _spu_init(int);
extern void _spu_FsetRXX(int, unsigned int, int);

struct SpuReverbState {
    int mode;
    short left;
    short right;
    int f8;
    int fC;
};

extern struct SpuReverbState D_8019487C;
extern int D_8019486C;
extern int D_80194870;
extern int D_80194874;
extern int spuReverbStarts[10];
extern int D_80194868;
extern int D_801948F4;
extern unsigned int D_80194864;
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
    D_8019486C = 0;
    D_80194870 = 0;
    D_8019487C.mode = 0;
    D_8019487C.left = 0;
    D_8019487C.right = 0;
    D_8019487C.f8 = 0;
    D_8019487C.fC = 0;
    D_80194874 = spuReverbStarts[0];
    _spu_FsetRXX(0xD1, spuReverbStarts[0], 0);
    spuBlockLimit = 0;
    spuLastBlock = 0;
    spuBlocks = 0;
    D_80194868 = 0;
    D_801948F4 = 0;
    D_80194864 = 0;
    spuRequestMask = 0;
    spuPendingKeys = 0;
    spuEnvironment = 0;
}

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
