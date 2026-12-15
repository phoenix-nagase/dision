/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 164, built 168 (12 word(s) differ word by word) */
#include "common.h"

extern int func_800DEDF0(int, int);
extern int func_800DECA8(int, int);
extern int func_800DEE08(int, int, int, int);
extern char *D_80112DC0;
extern char *volatile D_80112DF8; /* pointer reloaded before each access */

void func_800E8FC4(void)
{
    int r;

    r = func_800DEDF0(1, 0xC02);
    func_800DECA8(1, r);
    func_800DEE08(2, 0, 0, 0);
    func_800DEE08(3, 1, 0, 0x14);
    *(char *)(*(int *)(D_80112DC0 + 0x5C) + 1) = 0x37;
    *(char *)(D_80112DF8 + 9) = 1;
    *(char *)(D_80112DF8 + 3) = 0;
    *(char *)(D_80112DF8 + 1) = *(char *)(D_80112DF8 + 1) + 1;
}
