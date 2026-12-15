/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 196, built 200 (21 word(s) differ word by word) */
#include "common.h"

extern void func_80088254(int, int, int);
extern void func_8002F460(int, void *, int);
extern int *D_800BCE54;

void func_80088A84(int arg0, void *arg1)
{
    int *p = (int *)arg1;
    int i;
    int base;
    int a;
    int b;

    if (arg0 == *(short *)((char *)arg1 + 2) - 1)
    {
        base = p[1] + (int)0xFFE0C000;
        a = p[2];
        b = p[3];
        for (i = 0; i < 4; i++)
        {
            func_80088254(base, a, b);
            base += 0xFA000;
        }
        if (*D_800BCE54 & 2)
        {
            func_8002F460(0x18, (char *)arg1 + 4, 1);
        }
    }
}
