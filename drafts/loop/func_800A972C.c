/* claude-sonnet-5-5, round 1 of 4: size differs: retail 560, built 544 (131 word(s) differ word by word) */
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

extern volatile unsigned int *D_800BBA6C;
extern short D_800BB968;
extern short D_800BB96A;
extern unsigned int D_800CA308[];
extern unsigned int D_800CA330[];
extern int func_800A9ED8(int);
extern void func_800A9E90(void *);

int func_800A972C(short *r, int a)
{
    int w = r[2];
    int h;
    unsigned int *p = D_800CA308;
    unsigned int *q = D_800CA330;

    if (w < 0) w = 0;
    else if (w > D_800BB968 - 1) w = D_800BB968 - 1;
    r[2] = w;
    h = r[3];
    if (h < 0) h = 0;
    else if (h > D_800BB96A - 1) h = D_800BB96A - 1;
    r[3] = h;

    if ((r[0] & 0x3F) || (r[2] & 0x3F)) {
        p[0] = ((unsigned int)q & 0xFFFFFF) | 0x8000000;
        p[1] = 0xE3000000;
        p[2] = 0xE4FFFFFF;
        p[3] = 0xE5000000;
        p[4] = 0xE6000000;
        p[5] = (*D_800BBA6C & 0x7FF) | (((unsigned)a >> 31) << 10) | 0xE1000000;
        p[6] = ((unsigned)a & 0xFFFFFF) | 0x60000000;
        p[7] = *(unsigned int *)r;
        p[8] = *(unsigned int *)(r + 2);
        q[0] = 0x3FFFFFF;
        q[1] = func_800A9ED8(3) | 0xE3000000;
        q[2] = func_800A9ED8(4) | 0xE4000000;
        q[3] = func_800A9ED8(5) | 0xE5000000;
    } else {
        p[0] = 0x5FFFFFF;
        p[1] = 0xE6000000;
        p[3] = ((unsigned)a & 0xFFFFFF) | 0x2000000;
        p[2] = (*D_800BBA6C & 0x7FF) | (((unsigned)a >> 31) << 10) | 0xE1000000;
        p[4] = *(unsigned int *)r;
        p[5] = *(unsigned int *)(r + 2);
    }
    func_800A9E90(p);
    return 0;
}
