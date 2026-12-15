/* claude-sonnet-5-5, round 4 of 7: size differs: retail 316, built 320 (52 word(s) differ word by word) */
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

extern volatile unsigned int *D_8019303C;
extern volatile unsigned int *D_80193030;
extern int D_80193050;
extern int D_80193054;
extern void func_801282D4();
extern void func_80127DE8();
extern int func_80128308();

int func_80128198(int a0)
{
    int s0;

    if (a0 == 0) {
        func_801282D4();
        goto check;
    loop:
        func_80127DE8();
        if (func_80128308())
            return -1;
    check:
        if (D_80193050 != D_80193054)
            goto loop;
    wait:
        if (!(*D_8019303C & 0x1000000)) {
            if (*D_80193030 & 0x4000000)
                return 0;
        }
        if (func_80128308())
            return -1;
        goto wait;
    }
    s0 = (D_80193050 - D_80193054) & 0x3F;
    if (s0)
        func_80127DE8();
    if (!(*D_8019303C & 0x1000000)) {
        if (*D_80193030 & 0x4000000)
            return s0;
    }
    if (s0)
        return s0;
    return 1;
}
