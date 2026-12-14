/* z-ai/glm-5.3-flash, round 2 of 5: 16 word(s) differ */
#include "common.h"

extern unsigned char *D_800D1544;
extern void func_800CE0C0(int);
extern void func_800CDF88(void);

void func_800CE218(char *s)
{
    int c;
    unsigned char v;
    unsigned char *p;
    unsigned char *q;

    c = *(unsigned char *)s;
    s++;
    if (c == 0)
        return;

    while (c)
    {
        if (c < 0x20)
        {
            func_800CE0C0(c);
        }
        else
        {
            p = D_800D1544;
            q = p + p[0x451] * 44 + p[0x450];
            q[4] = c;
            p = D_800D1544;
            v = p[0x450] + 1;
            p[0x450] = v;
            if (v < 0x2C)
                goto next;
            func_800CDF88();
        }
    next:
        c = *(unsigned char *)s;
        s++;
    }
}
