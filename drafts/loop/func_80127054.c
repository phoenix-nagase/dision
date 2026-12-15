/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: 1 word(s) differ */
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

unsigned func_80127054(unsigned a0, unsigned a1, unsigned a2)
{
    unsigned v1;
    unsigned v0;

    v1 = 0xE1000000;
    if (a1)
        v1 |= 0x200;

    v0 = a2 & 0x9FF;
    if (a0)
        v0 |= 0x400;

    return v0 | v1;
}
