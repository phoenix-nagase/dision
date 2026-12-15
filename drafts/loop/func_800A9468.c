/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 152, built 160 (34 word(s) differ word by word) */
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

extern unsigned short D_800BB968;
extern unsigned short D_800BB96A;

int func_800A9468(int x, int y)
{
    if ((short)x < 0) {
        x = 0;
    } else if ((short)x > (short)D_800BB968 - 1) {
        x = D_800BB968 - 1;
    }
    if ((short)y < 0) {
        y = 0;
    } else if ((short)y > (short)D_800BB96A - 1) {
        y = D_800BB96A - 1;
    }
    return ((y & 0x3FF) << 10) | ((x & 0x3FF) | 0xE3000000);
}
