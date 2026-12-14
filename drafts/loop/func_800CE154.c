/* z-ai/glm-5.3-flash, round 5 of 7: 3 word(s) differ */
#include "common.h"

extern unsigned char *volatile D_800D1544;
extern void func_800CE0C0(void);
extern void func_800CDF88(void);
extern void func_8002DBE0(int);

void func_800CE154(int arg)
{
    unsigned char t;
    unsigned char *p;
    int i;

    if (arg < 0x20) {
        func_800CE0C0();
        if (arg != 0) {
            func_8002DBE0(0x3F);
        }
    } else {
        p = D_800D1544;
        i = p[0x451];
        p += i * 44 + p[0x450];
        p[4] = arg;
        t = D_800D1544[0x450] + 1;
        D_800D1544[0x450] = t;
        if (t >= 0x2C) {
            func_800CDF88();
        }
        D_800D1544[0x453] = 0;
        func_8002DBE0(0x3F);
    }
}
