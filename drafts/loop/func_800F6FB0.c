/* z-ai/glm-5.3-flash, round 2 of 5: 15 word(s) differ */
#include "common.h"

extern int func_800F6EC0();

void func_800F6FB0(void *a, int b, void *c)
{
    int r;
    unsigned short t;

    r = func_800F6EC0(a, b, c);
    *(unsigned short *)((char *)a + 0x2) += 1;
    *(unsigned short *)((char *)a + 0xA) += 1;
    t = *(unsigned short *)((char *)a + 0x6) + 1;
    func_800F6EC0(a, r, c);
    *(unsigned short *)((char *)a + 0x6) = t;
}
