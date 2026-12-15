/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 212, built 240 (60 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern char D_801934E8[];
extern int D_8019311C;
extern void (*D_80193118)();

void func_8012C1E0(void)
{
    int *p = (int *)D_801934E8;

    p[2] += p[4] * 4;
    *(volatile int *)&p[5] = *(volatile int *)&p[5] - 1;
    p[8] = p[8] + 1;

    if (*(volatile int *)&p[5] != 0)
        return;

    CdReadyCallback((CdlCB)p[10]);

    if (D_8019311C & 1) {
        CdDataCallback((void (*)())p[11]);
    }

    CdControlB(9, 0, 0);
    CdSyncCallback((CdlCB)p[9]);

    if (D_80193118) {
        D_80193118(2, p[12]);
    }
}
