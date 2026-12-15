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

extern u16 D_80192F2C;
extern u16 D_80192F2E;

int func_80127074(int x, int y)
{
    if ((s16)x < 0) {
        x = 0;
    } else if ((s16)x > (s16)D_80192F2C - 1) {
        x = D_80192F2C - 1;
    }

    if ((s16)y < 0) {
        y = 0;
    } else if ((s16)y > (s16)D_80192F2E - 1) {
        y = D_80192F2E - 1;
    }

    return (x & 0x3FF) | 0xE3000000 | ((y & 0x3FF) << 10);
}
