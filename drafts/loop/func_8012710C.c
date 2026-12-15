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

extern unsigned short D_80192F2C;
extern unsigned short D_80192F2E;

int func_8012710C(int a0, int a1)
{
    int x = a0;
    int y = a1;

    if ((short)x < 0) {
        x = 0;
    } else if ((short)x > (short)D_80192F2C - 1) {
        x = D_80192F2C - 1;
    }

    if ((short)y < 0) {
        y = 0;
    } else if ((short)y > (short)D_80192F2E - 1) {
        y = D_80192F2E - 1;
    }

    return ((y & 0x3FF) << 10) | ((x & 0x3FF) | 0xE4000000);
}
