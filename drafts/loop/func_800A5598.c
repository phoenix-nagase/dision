/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 52, built 48 (13 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

typedef struct {
    CdlCB cb;
    char pad[0x20];
    int field24;
} S_800B65AC;

extern S_800B65AC D_800B65AC[];

void func_800A5598(void)
{
    CdSyncCallback(D_800B65AC[0].cb);
    D_800B65AC[-1].field24 = 0;
}
