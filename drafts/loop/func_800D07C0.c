/* z-ai/glm-5.3-flash, round 2 of 5: 4 word(s) differ */
#include "common.h"

extern char *D_800BCE60;
extern char D_80112DD0[];
extern void (*D_80109D78[])(char *p);

void func_800D07C0(void)
{
    char *p;
    int off;

    p = D_80112DD0;
    off = *(int *)(D_800BCE60 + 4) * 252 + 8;
    *(int *)(p + 0x200) = (int)(p + off);
    D_80109D78[*(unsigned char *)p](p);
}
