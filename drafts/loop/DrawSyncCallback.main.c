/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 24 word(s) differ */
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

extern u8 D_80192F2A;
extern void (*D_80192F24)();
extern char D_801229B4[];

u_int DrawSyncCallback(void (*func)(void))
{
    u_int old;

    if (D_80192F2A >= 2) {
        D_80192F24(D_801229B4, func);
    }

    old = *(u_int *)(&D_80192F2A + 0xA);
    *(u_int *)(&D_80192F2A + 0xA) = (u_int)func;
    return old;
}
