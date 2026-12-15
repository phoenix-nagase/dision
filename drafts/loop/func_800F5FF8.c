/* z-ai/glm-5.3-flash, round 1 of 4: 6 word(s) differ */
#include "common.h"

extern char *D_80112E04;

void func_800F5FF8(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        D_80112E04[i * 0x2C + 0x139] = 0;
        D_80112E04[i * 0x2C + 0x138] = 0;
        D_80112E04[i * 0x2C + 0x110] = 0;
    }
    for (i = 0; i < 8; i++) {
        D_80112E04[i * 0x2C + 0x299] = 0;
        D_80112E04[i * 0x2C + 0x298] = 0;
        D_80112E04[i * 0x2C + 0x270] = 0;
    }
    D_80112E04[0x3D0] = 0;
    D_80112E04[0x3D1] = 0;
}
