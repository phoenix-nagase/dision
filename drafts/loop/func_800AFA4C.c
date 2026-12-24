/* claude-opus-5-5, round 2 of 2: size differs: retail 120, built 128 (15 word(s) differ word by word) */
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
#include "ace3/functions.h"

extern int padPatchRecordLink[];   /* pad_patch_chain: [0]=next, [1]=func1, [2]=func2, [3]=pad */
extern int D_800CBFBC[];
extern int D_800CBFC4;
extern int handlePadPatchVBlank();
extern int isPadVBlankPending();
extern int SysDeqIntRP(int, int *);
extern int SysEnqIntRP(int, int *);

/* header declares this void; original returned 1 (addiu $v0,1 before exit) */
void func_800AFA4C(void)
{
    int *p;

    EnterCriticalSection();
    p = D_800CBFBC;
    p[0] = (int)handlePadPatchVBlank;
    p[1] = (int)isPadVBlankPending;
    padPatchRecordLink[0] = 0;
    D_800CBFC4 = 0;
    SysDeqIntRP(1, p - 1);
    SysEnqIntRP(1, p - 1);
    ExitCriticalSection();
}
