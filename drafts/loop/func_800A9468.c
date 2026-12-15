/* claude-opus-5-5, round 1 of 2: size differs: retail 152, built 160 (37 word(s) differ word by word) */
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

u_long func_800A9468(short x, short y)
{
    x = (x < 0) ? 0 : ((x > D_800BB968 - 1) ? D_800BB968 - 1 : x);
    y = (y < 0) ? 0 : ((y > D_800BB96A - 1) ? D_800BB96A - 1 : y);
    return ((y & 0x3ff) << 10) | ((x & 0x3ff) | 0xE3000000);
}
