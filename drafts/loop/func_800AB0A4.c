/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 280, built 288 (22 word(s) differ word by word) */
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

extern char D_80025284[];
extern char D_80025290[];
extern char D_8002529C[];
extern int printf(const char *, ...);

int func_800AB0A4(u32 *a0, u32 *a1)
{
    u32 *p;
    u32 n;
    u32 m;

    p = a0;
    if (*p != 0x10)
        return -1;
    p++;
    a1[0] = *p;
    p++;
    if (GetGraphDebug() == 2)
        printf(D_80025284, 0x10);
    if (GetGraphDebug() == 2)
        printf(D_80025290, a1[0]);
    if (GetGraphDebug() == 2)
        printf(D_8002529C, p);
    if (a1[0] & 8) {
        n = *p >> 2;
        a1[1] = (u32)(p + 1);
        a1[2] = (u32)(p + 3);
        p += n;
    } else {
        n = 0;
        a1[1] = 0;
        a1[2] = 0;
    }
    m = *p >> 2;
    a1[3] = (u32)(p + 1);
    a1[4] = (u32)(p + 3);
    return n + (m + 2);
}
