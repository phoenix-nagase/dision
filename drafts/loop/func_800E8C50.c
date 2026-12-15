/* z-ai/glm-5.3-flash, round 1 of 4: 6 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char *D_80112DF8;

void func_800E8C50(void)
{
    int r;

    r = func_800E5100(D_80112DF8[4], 1);
    if (r == -1) {
        *(unsigned char *)(*D_80112DC0 + 0x5C + 1) = 0x50;
        D_80112DF8[1] = 6;
        r = 2;
    }
    if (r == 2) {
        *(unsigned char *)(*D_80112DC0 + 0x5C + 1) = 0x51;
        D_80112DF8[1] = 6;
        r = 1;
    }
    if (r == 1) {
        D_80112DF8[1] = D_80112DF8[1] + 1;
    }
}
