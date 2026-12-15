/* z-ai/glm-5.3-flash, round 2 of 5: 4 word(s) differ */
#include "common.h"

extern int *D_80112DF0;

void func_800E37F8(void)
{
    int i;

    D_80112DF0 = (int *)func_80027410(0x360);
    D_80112DF0[0xBA] = (int)func_80027410(0x80);
    for (i = 0; i < 4; i++) {
        if (i < 3) {
            D_80112DF0[0xBB + i] = (int)func_80027410(0x480);
        } else {
            D_80112DF0[0xBE] = (int)func_80027410(0x480);
        }
    }
    for (i = 0; i < 7; i++) {
        int t;

        t = (int)func_80027410(0x180);
        if (i < 6) {
            D_80112DF0[0xBF + i] = t;
        } else {
            D_80112DF0[0xC5] = t;
        }
    }
}
