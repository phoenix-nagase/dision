/* claude-sonnet-5-5, round 1 of 4: size differs: retail 504, built 496 (121 word(s) differ word by word) */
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

extern short D_800BB968;
extern short D_800BB96A;

void SetDrawEnv(DR_ENV *dr_env, DRAWENV *env)
{
    int n = 7;
    unsigned int *c = (unsigned int *)dr_env;
    RECT r;

    c[1] = func_800A9468(env->clip.x, env->clip.y);
    c[2] = func_800A9500(env->clip.x + env->clip.w - 1, env->clip.y + env->clip.h - 1);
    c[3] = func_800A9598(env->ofs[0], env->ofs[1]);
    c[4] = func_800A9448(env->dtd, env->dfe, env->tpage);
    c[5] = c[4] = func_800A95B4(&env->tw);
    c[6] = 0xE6000000 | 0;
    if (env->isbg) {
        r.x = env->clip.x;
        r.y = env->clip.y;
        r.w = env->clip.w;
        r.h = env->clip.h;
        if (r.w < 0)
            r.w = 0;
        else if (r.w > D_800BB968 - 1)
            r.w = D_800BB968 - 1;
        if (r.h < 0)
            r.h = 0;
        else if (r.h > D_800BB96A - 1)
            r.h = D_800BB96A - 1;
        r.x -= env->ofs[0];
        r.y -= env->ofs[1];
        c[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
        c[n++] = *(unsigned int *)&r.x;
        c[n++] = *(unsigned int *)&r.w;
    }
    ((unsigned char *)dr_env)[3] = n - 1;
}
