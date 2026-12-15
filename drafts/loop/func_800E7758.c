/* z-ai/glm-5.3-flash, round 2 of 5: 17 word(s) differ */
#include "common.h"

extern unsigned char *D_80112DF8;
extern int func_800DEDF0(int, int);
extern int func_800E267C(int);
extern int func_800DEE08(int, int, int, int);

void func_800E7758(void)
{
    D_80112DF8[8] = 1;
    func_800DEDF0(1, 0xC01);

    if (func_800E267C(0) != 0)
    {
        if (func_800E267C(1) != 0)
        {
            D_80112DF8[0] = 2;
            return;
        }
    }

    func_800DEE08(5, 1, 0, 0x14);
    D_80112DF8[1] = D_80112DF8[1] + 1;
}
