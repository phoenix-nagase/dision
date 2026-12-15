/* claude-sonnet-5-5, round 1 of 4: size differs: retail 192, built 368 (92 word(s) differ word by word) */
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

extern char D_80122A9C[];
extern unsigned char D_80192F2A;
extern void (*D_80192F24)();
extern int *D_80192F20;
extern void func_80126DE4(void *, void *);
extern void *memcpy(void *, const void *, unsigned);

DRAWENV *PutDrawEnv(DRAWENV *env)
{
    unsigned *p;
    if (D_80192F2A >= 2) {
        D_80192F24(D_80122A9C, env);
    }
    p = (unsigned *)((char *)env + 0x1C);
    func_80126DE4(p, env);
    *p = *p | 0xFFFFFF;
    ((void (*)(int, void *, int, int))D_80192F20[2])(D_80192F20[6], p, 0x40, 0);
    memcpy(&D_80192F2A + 0xE, env, 0x5C);
    return env;
}
