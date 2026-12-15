/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 56, built 64 (2 word(s) differ word by word) */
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

extern void DisablePAD(void);
extern void StopPAD2(void);
extern void func_800AFAC4(void);
extern int D_800BCB34;

void StopPAD(void)
{
    DisablePAD();
    StopPAD2();
    func_800AFAC4();
    D_800BCB34 = 0;
}
