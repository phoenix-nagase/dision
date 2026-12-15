/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: 4 word(s) differ */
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

u32 func_800A9448(u32 a0, u32 a1, u32 a2)
{
    u32 v1 = 0xE1000000;

    if (a1) {
        v1 |= 0x200;
    }

    return v1 | ((a2 & 0x9FF) | (a0 ? 0x400 : 0));
}
