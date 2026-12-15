/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 40, built 48 (2 word(s) differ word by word) */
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

extern void DMACallback(int, void (*)(void));
extern void func_800AA1DC(void);

void _GPU_ResetCallback(void)
{
    DMACallback(2, func_800AA1DC);
}
