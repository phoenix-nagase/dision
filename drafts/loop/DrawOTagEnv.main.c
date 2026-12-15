/* claude-sonnet-5-5, round 3 of 6: size differs: retail 216, built 224 (13 word(s) differ word by word) */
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

extern int *D_80192F20;
extern void (*D_80192F24)();
extern unsigned char D_80192F2A;
extern char D_80122AB4[];
extern void func_80126DE4(void *, void *);
extern void *memcpy(void *, const void *, int);

void DrawOTagEnv(u_long *p, DRAWENV *env)
{
    unsigned char *base = &D_80192F2A;
    unsigned long *tag;

    if (*base >= 2) {
        D_80192F24(D_80122AB4, p, env);
    }
    tag = (unsigned long *)((char *)env + 0x1C);
    func_80126DE4(tag, env);
    *tag = (*tag & 0xFF000000) | ((unsigned long)p & 0xFFFFFF);
    ((void (*)(int, void *, int, int))D_80192F20[2])(D_80192F20[6], tag, 0x40, 0);
    memcpy(base + 0xE, env, 0x5C);
}
