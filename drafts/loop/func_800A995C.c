/* claude-sonnet-5-5, round 1 of 4: size differs: retail 572, built 576 (133 word(s) differ word by word) */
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

extern volatile unsigned int *D_800BBA74;
extern volatile unsigned int *D_800BBA78;
extern volatile unsigned int *D_800BBA70;
extern volatile unsigned int *D_800BBA68;
extern volatile unsigned int *D_800BBA6C;
extern short D_800BB968;
extern short D_800BB96A;
extern int func_800AA6C8();
extern int func_800AA6FC();

int func_800A995C(short *r, unsigned int *p)
{
    int mode = 0;
    int n, blocks, rem, t;
    short w, h;

    func_800AA6C8();
    if (r[2] < 0) w = 0;
    else if (D_800BB968 < r[2]) w = D_800BB968;
    else w = r[2];
    r[2] = w;
    if (r[3] < 0) h = 0;
    else if (D_800BB96A < r[3]) h = D_800BB96A;
    else h = r[3];
    r[3] = h;
    t = r[2] * h + 1;
    n = (t + ((unsigned)t >> 31)) >> 1;
    blocks = t / 2 >> 4;
    if (n <= 0) return -1;
    rem = n - (blocks << 4);
    if (!(*D_800BBA6C & 0x4000000)) {
        do {
            if (func_800AA6FC()) return -1;
        } while (!(*D_800BBA6C & 0x4000000));
    }
    *D_800BBA6C = 0x4000000;
    *D_800BBA68 = 0x1000000;
    *D_800BBA68 = mode ? 0xB0000000 : 0xA0000000;
    *D_800BBA68 = ((unsigned int *)r)[0];
    *D_800BBA68 = ((unsigned int *)r)[1];
    while (rem-- != 0) {
        *D_800BBA68 = *p++;
    }
    if (blocks) {
        *D_800BBA6C = 0x4000002;
        *D_800BBA70 = (unsigned int)p;
        *D_800BBA74 = (blocks << 16) | 0x10;
        *D_800BBA78 = 0x1000201;
    }
    return 0;
}
