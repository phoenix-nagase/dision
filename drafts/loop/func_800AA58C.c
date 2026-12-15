/* claude-sonnet-5-5, round 1 of 4: size differs: retail 316, built 336 (17 word(s) differ word by word) */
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

extern volatile unsigned int *D_800BBA78;
extern volatile unsigned int *D_800BBA6C;
extern volatile int D_800BBA8C;
extern volatile int D_800BBA90;
extern void func_800AA6C8();
extern void func_800AA1DC();
extern int func_800AA6FC();

int func_800AA58C(int mode)
{
    int n;

    if (mode == 0) {
        func_800AA6C8();
        while (D_800BBA8C != D_800BBA90) {
            func_800AA1DC();
            if (func_800AA6FC()) {
                return -1;
            }
        }
        while ((*D_800BBA78 & 0x1000000) || !(*D_800BBA6C & 0x4000000)) {
            if (func_800AA6FC()) {
                return -1;
            }
        }
        return 0;
    }
    n = (D_800BBA8C - D_800BBA90) & 0x3F;
    if (n) {
        func_800AA1DC();
    }
    if (!(*D_800BBA78 & 0x1000000) && (*D_800BBA6C & 0x4000000)) {
        return n;
    }
    if (n) {
        return n;
    }
    return 1;
}
