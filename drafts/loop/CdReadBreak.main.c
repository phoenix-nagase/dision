/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 140, built 144 (30 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_8019311C;
extern char D_801934E8[];

void CdReadBreak(void)
{
    if (D_8019311C & 1) {
        CdDataSync(0);
    }

    *(int *)(D_801934E8 + 0x14) = 0;
    CdReadyCallback(*(CdlCB *)(D_801934E8 + 0x28));

    if (D_8019311C & 1) {
        CdDataCallback(*(void (**)())(D_801934E8 + 0x2C));
    }

    CdControlB(9, 0, 0);
    CdSyncCallback(*(CdlCB *)(D_801934E8 + 0x24));
}
