/* z-ai/glm-5.3-flash, round 1 of 4: 13 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern int func_800D9024();

void func_800D90E8(int a, int b, int c)
{
    int r;

    r = func_800D9024(a);
    func_800D9024(a, r, c);
    *(u16 *)(a + 2) = *(u16 *)(a + 2) + 1;
    *(u16 *)(a + 6) = *(u16 *)(a + 6) + 1;
}
