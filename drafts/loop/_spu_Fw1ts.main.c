/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 92, built 96 (8 word(s) differ word by word) */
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

void _spu_Fw1ts(void)
{
    volatile int i;
    volatile int a;

    a = 0xD;
    for (i = 0; i < 0x3C; i++) {
        a = a * 13;
    }
}
