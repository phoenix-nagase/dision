/* z-ai/glm-5.3-flash, round 1 of 4: 21 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/functions.h"

extern int D_800BCBA8[];
extern int D_800BCBAC[];
extern int D_800BCE80;

void func_80029D70(unsigned char arg, int *src)
{
    D_800BCBA8[10] = src[0];
    D_800BCBA8[11] = src[1];

    if (arg == 1) {
        if (D_800BCBA8[9] != 0 && DecDCToutSync(1)) {
            D_800BCE80 = arg;
        } else {
            func_80029BD8();
        }
    } else {
        D_800BCBAC[13] = 5;
    }
}
