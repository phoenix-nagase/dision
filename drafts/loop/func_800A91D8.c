/* claude-sonnet-5-5, round 4 of 7: 96 word(s) differ */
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

void func_800A91D8(u32 *p, short *env)
{
    RECT r;
    int n;

    p[1] = func_800A9468(env[0], env[1]);
    p[2] = func_800A9500((short)(env[2] + env[0] - 1), (short)(env[1] + env[3] - 1));
    p[3] = func_800A9598(env[4], env[5]);
    p[4] = func_800A9448(((unsigned char *)env)[0x17], ((unsigned char *)env)[0x16], (unsigned short)env[10]);
    p[5] = func_800A95B4((void *)(env + 6));
    p[6] = 0xE6000000;
    n = 7;
    if (((unsigned char *)env)[0x18]) {
        r.x = env[0];
        r.y = env[1];
        r.w = env[2];
        r.h = env[3];
        r.w = (r.w < 0) ? 0 : ((r.w > D_800BB968 - 1) ? D_800BB968 - 1 : r.w);
        r.h = (r.h < 0) ? 0 : ((r.h > D_800BB96A - 1) ? D_800BB96A - 1 : r.h);
        if ((r.x & 0x3F) || (r.w & 0x3F)) {
            r.x = r.x - env[4];
            r.y = r.y - env[5];
            p[n++] = 0x60000000 | (((unsigned char *)env)[0x1B] << 16) | (((unsigned char *)env)[0x1A] << 8) | ((unsigned char *)env)[0x19];
            p[n++] = *(u32 *)&r.x;
            p[n++] = *(u32 *)&r.w;
        } else {
            p[n++] = 0x02000000 | (((unsigned char *)env)[0x1B] << 16) | (((unsigned char *)env)[0x1A] << 8) | ((unsigned char *)env)[0x19];
            p[n++] = *(u32 *)&r.x;
            p[n++] = *(u32 *)&r.w;
        }
    }
    ((unsigned char *)p)[3] = n - 1;
}
