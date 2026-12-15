/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 40, built 48 (2 word(s) differ word by word) */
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

void SetDrawStp(void *p, int dfe)
{
    ((u8 *)p)[3] = 2;
    if (dfe != 0)
        *(u32 *)((u8 *)p + 4) = 0xE6000001;
    else
        *(u32 *)((u8 *)p + 4) = 0xE6000000;
    *(u32 *)((u8 *)p + 8) = 0;
}
