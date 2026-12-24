/* claude-sonnet-5-5, round 3 of 6: 73 word(s) differ */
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

extern volatile unsigned int *D_800BBA78;
extern volatile unsigned int *D_800BBA6C;
extern volatile int D_800BBA8C;
extern volatile int D_800BBA90;
extern int D_800BBA98;
extern volatile int gpuDrawSyncCallback;
extern int gpuDrawSyncPending[];
struct GpuQ {
    void (*fn)(int, int);
    int a0;
    int a1;
    int pad[21];
};
extern struct GpuQ D_800CA458[];

int func_800AA1DC(void)
{
    unsigned int m1 = 0x1000000;
    unsigned int m4 = 0x4000000;
    if (*D_800BBA78 & m1) {
        return 1;
    }
    D_800BBA98 = SetIntrMask(0);
    if (D_800BBA8C != D_800BBA90 && !(*D_800BBA78 & m1)) {
        do {
            volatile unsigned int *g;
            if (((D_800BBA90 + 1) & 0x3F) == D_800BBA8C && gpuDrawSyncCallback == 0) {
                DMACallback(2, 0);
            }
            g = D_800BBA6C;
            if (!(*g & m4)) {
                while (!(*g & 0x4000000))
                    ;
            }
            D_800CA458[D_800BBA90].fn(D_800CA458[D_800BBA90].a0, D_800CA458[D_800BBA90].a1);
            D_800BBA90 = (D_800BBA90 + 1) & 0x3F;
        } while (D_800BBA8C != D_800BBA90 && !(*D_800BBA78 & m1));
    }
    SetIntrMask(D_800BBA98);
    if (D_800BBA8C == D_800BBA90 && !(*D_800BBA78 & 0x1000000)) {
        if (gpuDrawSyncPending[0] != 0 && gpuDrawSyncPending[1] != 0) {
            void (*cb)(void) = (void (*)(void))gpuDrawSyncPending[1];
            gpuDrawSyncPending[0] = 0;
            cb();
        }
    }
    return (D_800BBA8C - D_800BBA90) & 0x3F;
}
