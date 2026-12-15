/* z-ai/glm-5.3-flash, round 1 of 4: 7 word(s) differ */
#include "common.h"

extern short *D_80112DC4;

short func_800DED38(int a0, int a1)
{
    return *(short *)((char *)D_80112DC4[a0] + a1 * 6 + 0xA);
}
