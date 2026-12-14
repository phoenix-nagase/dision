/* z-ai/glm-5.3-flash, round 5 of 7: 29 word(s) differ */
#include "common.h"

extern unsigned char *D_800BCE60;
extern unsigned char *D_800D1544;
extern void func_800CDF88(void);
extern void func_8002DBE0(int);

void func_800CE498(unsigned char *a0)
{
    int c, v;

    c = D_800BCE60[a0[3] + 0x948];
    if (c == 0 || c >= 0x20) return;

    v = D_800D1544[0x451];
    *(D_800D1544 + v * 44 + D_800D1544[0x450] + 4) = c;

    v = D_800D1544[0x450] + 1;
    D_800D1544[0x450] = v;
    if ((unsigned char)v >= 0x2C)
        func_800CDF88();

    func_8002DBE0(0x3F);
    D_800D1544[0x453] = 0;
}
