/* z-ai/glm-5.3-flash, round 1 of 4: 1 word(s) differ */
#include "common.h"

extern int *D_80112E1C;
extern int *D_80112DC0;

void func_800FD958(void)
{
    int *p;
    int one;

    one = 1;
    p = D_80112E1C;
    *(unsigned char *)p = one;
    func_800FD7D0(((char *)D_80112E1C)[5]);
    func_800FD8F4(((char *)D_80112E1C)[4]);
    *(unsigned char *)(*(int *)((int)D_80112DC0) + 0x2F) = one;
}
