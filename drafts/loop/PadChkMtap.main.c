/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 76, built 80 (14 word(s) differ word by word) */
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

extern int D_80194EF4;
extern u8 *D_80194EDC;

int PadChkMtap(int a0)
{
    if (D_80194EF4 == 0)
        return 0;

    return D_80194EDC[(((a0 >> 4) * 15) << 4) + 0xE8] == 8;
}
