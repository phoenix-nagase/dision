/* z-ai/glm-5.3-flash, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern int *D_800BCE60;
extern char D_80112DC4[];

int func_800CD7C0(void)
{
    int *p;
    char *base;
    int v;

    p = D_800BCE60;
    v = p[1];
    base = D_80112DC4;
    v = *(int *)(base + (v << 2) + 0x278);
    *(int *)(base + 0x274) = v;
    return 1;
}
