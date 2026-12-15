/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 152, built 160 (36 word(s) differ word by word) */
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

extern short D_800BB968;
extern short D_800BB96A;

int func_800A9500(int x, int y)
{
    short sx;
    short sy;

    sx = x;
    if (sx < 0)
        x = 0;
    else if (sx > D_800BB968 - 1)
        x = (unsigned short)D_800BB968 - 1;

    sy = y;
    if (sy < 0)
        y = 0;
    else if (sy > D_800BB96A - 1)
        y = (unsigned short)D_800BB96A - 1;

    return 0xE4000000 | (x & 0x3FF) | ((y & 0x3FF) << 10);
}
