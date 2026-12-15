/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 36, built 28 (8 word(s) differ word by word) */
#include "common.h"

extern short D_80112DC0[];

short func_800DEEA8(int idx)
{
    return *(short *)((char *)D_80112DC0 + 0x50 + idx * 2);
}
