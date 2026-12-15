/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 100, built 104 (3 word(s) differ word by word) */
#include "common.h"

extern u8 *D_80112E04;
extern u8 *D_800BCE60;

int func_800F5A24(void)
{
    u8 *p;
    u16 v;

    p = D_80112E04;
    if (*p == 0) {
        return 0;
    }
    if ((short)*(u16 *)(p + 2) < (int)(*(u16 *)(D_800BCE60 + 0x3BA) / 30)) {
        v = *(u16 *)(p + 2) + 1;
        *(u16 *)(p + 2) = v;
        return v;
    }
    return 0;
}
