/* claude-opus-5-5, round 1 of 2: size differs: retail 52, built 48 (13 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern CdlCB D_800B65AC[];

void func_800A5598(void)
{
    CdlCB *p = D_800B65AC;
    CdSyncCallback(*p);
    ((int *)p)[-1] = 0;
}
