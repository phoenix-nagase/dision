/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: 5 word(s) differ */
#include "common.h"

void SetDrawTPage(u32 *p, int a1, int a2, int a3) {
    u32 m;
    u32 c;

    ((u8 *)p)[3] = 1;

    c = 0xE1000000;
    if (a2) c |= 0x200;

    m = a3 & 0x9FF;
    if (a1) m |= 0x400;

    p[1] = c | m;
}
