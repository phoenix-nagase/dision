/* z-ai/glm-5.3-flash, round 1 of 4: 6 word(s) differ */
#include "common.h"

extern struct { unsigned char pad[0x264]; int field264; } *D_80112DC4;
extern unsigned char *D_80112E1C;
extern void func_800FEEF8(int arg);

void func_800FE180(void)
{
    D_80112DC4->field264 = 0;
    func_800FEEF8(D_80112E1C[6 + D_80112E1C[4] + D_80112E1C[5] * 4]);
    D_80112E1C[0]++;
}
