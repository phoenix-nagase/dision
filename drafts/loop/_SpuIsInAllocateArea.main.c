/* deepseek/deepseek-v4.1-flash-1214, round 5 of 7: 28 word(s) differ */
#include "common.h"

extern u32 *D_80194940;

int _SpuIsInAllocateArea(u32 addr)
{
    u32 *p;
    u32 v;

    p = D_80194940;
    if (p != 0) {
        for (;; p += 2) {
            v = *p;
            if (v & 0x80000000)
                continue;
            if (v & 0x40000000)
                return 0;
            v &= 0x0FFFFFFF;
            if (v >= addr)
                return 1;
            if (addr < v + p[1])
                return 1;
        }
    }
    return 0;
}
