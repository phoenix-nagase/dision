/* z-ai/glm-5.3-flash, round 3 of 6: 2 word(s) differ */
#include "common.h"

extern char *D_80112DF8;
extern void *D_80112DC0;
extern void func_800DEDF0(int, int);
extern void func_800DECA8(int, int);
extern void func_800DEE08(int, int, int, int);

void func_800EB4F4(void)
{
    char *p;

    D_80112DF8[8] = 1;
    func_800DEDF0(1, 0xC01);
    func_800DECA8(1, 0);
    func_800DEE08(2, 1, 0, 0x14);
    D_80112DF8[1] = D_80112DF8[1] + 1;
    p = *(char **)D_80112DC0;
    p[0x5C + 1] = 0x45;
}
