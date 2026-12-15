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

void SetPriority(u8 *p, int a1, int a2)
{
    u32 v;

    p[3] = 2;
    v = 0xE6000000;
    if (a1)
        v = 0xE6000002;
    *(u32 *)(p + 4) = v | (a2 != 0);
    *(u32 *)(p + 8) = 0;
}
