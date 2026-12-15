/* z-ai/glm-5.3-flash, round 4 of 7: 34 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_80024384[];
extern unsigned char *D_800BD048;

int func_80057084(volatile unsigned char *s, int a1)
{
    volatile int count = 0x40000;
    volatile int b;
    unsigned char t;
    volatile unsigned char *p;
    volatile unsigned char *q;

    if (a1 != 0)
        return s[3];

    while (s[3] == 0)
    {
        b = D_800BD048[4];
        count = count - 1;
        if (count > 0 && b == 0)
            continue;
        if (count <= 0)
            printf(D_80024384);
        t = !s[2];
        s[2] = t;
        p = s + t * 8;
        s[3] = 1;
        q = s + s[2] * 8;
        *(unsigned short *)(s + 0x28) = *(unsigned short *)(p + 0x18);
        *(unsigned short *)(s + 0x2A) = *(unsigned short *)(q + 0x1A);
    }
    return 1;
}
