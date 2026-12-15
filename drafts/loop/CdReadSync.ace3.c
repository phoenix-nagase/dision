/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 260, built 256 (54 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B65A0[];
extern void func_800A5910(int);

int CdReadSync(int mode, u_char *result)
{
    int ret;

    while (1) {
        if (VSync(-1) > D_800B65A0[0] + 0x4B0) {
            ret = -1;
            break;
        }
        if (D_800B65A0[-2] < 0 || VSync(-1) > D_800B65A0[-1] + 0x3C) {
            func_800A5910(1);
            ret = D_800B65A0[-7];
            break;
        }
        ret = D_800B65A0[-2];
        if (mode != 0)
            break;
        if (D_800B65A0[2] != 0) {
            if (ret == 0)
                continue;
        }
        if (ret > 0)
            continue;
        break;
    }

    CdReady(1, result);
    if (D_800B65A0[2] != 0 && ret == 0)
        return 1;
    return ret;
}
