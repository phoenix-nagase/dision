/* claude-sonnet-5-5, round 1 of 4: size differs: retail 412, built 204 (101 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_80062A38(int *a0, char *a1, int *a2, u32 *a3, int sh)
{
    int *out = a2;
    int i;
    int n = a0[0];
    int *p = a0 + 1;
    short *z = (short *)(a1 + 0x294);

    for (i = 0; i < n; i++, p += 9) {
        u32 w = p[1];
        int i0 = w & 0xFF;
        int i1 = (w >> 8) & 0xFF;
        int i2 = (w >> 16) & 0xFF;
        int i3 = w >> 24;
        int d = (z[i0] + z[i1] + z[i2] + z[i3]) >> 2;
        d >>= sh;
        if ((unsigned)(d - 0x1F) < 0x77D9) {
            u32 *ot = a3 + (d >> 3);
            *out = *ot | 0x0C000000;
            *ot = (u32)out & 0xFFFFFF;
            out += 13;
        }
    }
    return (int)out;
}
