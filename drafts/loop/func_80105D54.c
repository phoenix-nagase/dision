/* z-ai/glm-5.3-flash, round 5 of 7: 15 word(s) differ */
#include "common.h"

extern int func_800A60F8(short);
extern int func_800A61C8(short);
extern int *D_80112DAC;

int func_80105D54(void)
{
    int v0;
    int s1;
    int a1;

    if (D_80112DAC[0x78 / 4] <= 0)
        return 0;
    v0 = func_800A60F8(*(short *)((char *)D_80112DAC + 0x7E));
    s1 = D_80112DAC[0x74 / 4] * v0 / 4096;
    v0 = func_800A61C8(*(short *)((char *)D_80112DAC + 0x7E));
    a1 = D_80112DAC[0x74 / 4] * v0 / 4096;
    D_80112DAC[0x20 / 4] += s1;
    D_80112DAC[0x78 / 4] = D_80112DAC[0x78 / 4] - 1;
    D_80112DAC[0x28 / 4] += a1;
    return 1;
}
