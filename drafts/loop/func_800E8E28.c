/* z-ai/glm-5.3-flash, round 3 of 6: 16 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char *D_80112DF8;

int func_800E8E28(void)
{
    int r;

    r = func_800E53A0(D_80112DF8[4], D_80112DF8[5], 1);
    if (r == -1)
    {
        D_80112DF8[1] = 6;
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = 0x50;
        return 2;
    }
    if (r == 2)
    {
        D_80112DF8[1] = 6;
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = 0x51;
        return 1;
    }
    if (r == 1)
    {
        D_80112DF8[0] = 0xD;
        D_80112DF8[1] = 0;
        func_800DEE08(2, 0, 0, 0);
    }
}
