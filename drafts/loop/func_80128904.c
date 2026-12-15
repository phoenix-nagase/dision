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

extern void func_80127DE8();

void func_80128904(void)
{
    DMACallback(2, func_80127DE8);
}
