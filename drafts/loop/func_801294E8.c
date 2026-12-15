/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 60, built 64 (1 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int func_801294E8(void)
{
    if (CD_init() != 0) {
        return 0;
    }
    return CD_initvol() == 0;
}
