/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 20, built 32 (3 word(s) differ word by word) */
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

extern unsigned char D_801C9D48[];

unsigned char func_80127A48(int idx) {
    return D_801C9D48[idx];
}
