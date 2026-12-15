/* z-ai/glm-5.3-flash, round 4 of 7: 22 word(s) differ */
#include "common.h"

extern char *D_80112DDC;
extern char D_8010ACAC[];
extern void func_800DEE08(int, int, int, int);
extern void func_800DEDF0(int, int);

void func_800DC0A0(void)
{
    char *p;
    int r;

    p = D_80112DDC;
    r = ((int (**)(char *))D_8010ACAC)[*(int *)(p + 0x140)](p + 0x13A);
    if (r == 1)
    {
        p = D_80112DDC;
        *(int *)(p + 0x140) = *(int *)(p + 0x140) + 1;
        r = 2;
    }
    if (r == 2)
    {
        p = D_80112DDC;
        *(char *)(p + 1) = 1;
        *(int *)(p + 0x140) = 0;
        func_800DEE08(1, 1, 0, 0x1E);
        func_800DEDF0(2, 0x1000);
    }
}
