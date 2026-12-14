/* z-ai/glm-5.3-flash, round 1 of 4: 4 word(s) differ */
#include "common.h"

extern void *D_800DD9D0;
extern int func_800DA9A8(int, int);

void func_800CFD28(void)
{
    int pad[2];
    unsigned short *p = (unsigned short *)((char *)D_800DD9D0 + 0x4E);

    *p = *p + 1;
    func_800DA9A8(1, 0x1A);
}
