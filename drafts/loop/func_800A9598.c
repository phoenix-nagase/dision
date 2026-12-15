/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 28, built 32 (7 word(s) differ word by word) */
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

int func_800A9598(int a0, int a1)
{
    return ((a1 & 0x7FF) << 11) | ((a0 & 0x7FF) | 0xE5000000);
}
