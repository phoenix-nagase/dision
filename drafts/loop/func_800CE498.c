/* claude-sonnet-5-5, round 4 of 7: 2 word(s) differ */
#include "common.h"
#include "ovl4/functions.h"

extern unsigned char *D_800BCE60;
extern unsigned char *D_800D1544;
extern void func_8002DBE0(int);

void func_800CE498(unsigned char *a0)
{
    unsigned char *base;
    int c;
    unsigned char t;

    base = D_800BCE60;
    c = base[a0[3] + 0x948];
    if (c == 0) return;
    if (c < 0x20) return;

    (D_800D1544 + (D_800D1544[0x451] * 44 + D_800D1544[0x450]))[4] = c;

    t = D_800D1544[0x450] + 1;
    D_800D1544[0x450] = t;
    if (t >= 0x2C)
        func_800CDF88();

    D_800D1544[0x453] = 0;
    func_8002DBE0(0x3F);
}
