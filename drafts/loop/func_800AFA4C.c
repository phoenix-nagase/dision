/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 120, built 128 (19 word(s) differ word by word) */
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

extern int D_800CBFB8;
extern int D_800CBFBC;
extern int D_800CBFC4;
extern int func_800AFAFC();
extern int func_800AFB64();
extern int SysDeqIntRP(int, void *);
extern int SysEnqIntRP(int, void *);

int func_800AFA4C(void)
{
    int *p;
    int *q;

    EnterCriticalSection();
    p = &D_800CBFBC;
    q = p - 1;
    p[0] = (int)func_800AFAFC;
    p[1] = (int)func_800AFB64;
    D_800CBFB8 = 0;
    D_800CBFC4 = 0;
    SysDeqIntRP(1, q);
    SysEnqIntRP(1, q);
    ExitCriticalSection();
    return 1;
}
