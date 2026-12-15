/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 140, built 136 (31 word(s) differ word by word) */
#include "common.h"

extern u32 D_80194900;
extern u32 *D_80194940;

int _SpuIsInAllocateArea_(u32 addr)
{
    u32 *p;
    u32 v;
    u32 start;

    addr <<= D_80194900;
    if (D_80194940 == 0)
        return 0;

    p = D_80194940;
    while (1) {
        v = *p;
        if (v & 0x80000000) {
            p += 2;
            continue;
        }
        if (v & 0x40000000)
            return 0;

        start = v & 0x0FFFFFFF;
        if (start >= addr)
            return 1;
        if (addr < start + p[1])
            return 1;

        p += 2;
    }
}
