/* z-ai/glm-5.3-flash, round 3 of 6: 15 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern int *D_800C6FD0;
extern char D_800BCEC0[];

void func_8004960C(int a0)
{
    char pad[8];
    int *p;
    char *q;

    p = &D_800C6FD0[a0];
    *p |= 0x20;
    q = D_800BCEC0 + a0 * 0x4C;
    func_80044188(*(short *)(q + 0x9C), q + 0x8C, (int)&pad);
}
