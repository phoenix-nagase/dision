/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 216, built 400 (68 word(s) differ word by word) */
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

extern GpuDriver *D_80192F20;
extern void (*D_80192F24)();
extern u8 D_80192F2A[];
extern char D_80122AB4[];
extern void func_80126DE4(u_long *, DRAWENV *);

void DrawOTagEnv(u_long *p, DRAWENV *env)
{
    u32 *drv;

    if (D_80192F2A[0] >= 2) {
        D_80192F24(D_80122AB4, p, env);
    }
    func_80126DE4((u_long *)((char *)env + 0x1C), env);
    *(u_long *)((char *)env + 0x1C) =
        (*(u_long *)((char *)env + 0x1C) & 0xFF000000) |
        ((u_long)p & 0xFFFFFF);
    drv = (u32 *)D_80192F20;
    ((void (*)())drv[2])((void *)drv[6],
                         (u_long *)((char *)env + 0x1C), 0x40, 0);
    memcpy(D_80192F2A + 0xE, env, 0x5C);
}
