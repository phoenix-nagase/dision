/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 72, built 80 (17 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned int *D_800BBBD8;
extern int func_800ACDF8(void);

int DecDCToutSync(int a0)
{
    if (a0 == 0)
        return func_800ACDF8();
    return (*D_800BBBD8 >> 24) & 1;
}
