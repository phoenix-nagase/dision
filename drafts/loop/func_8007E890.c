/* z-ai/glm-5.3-flash, round 1 of 4: 4 word(s) differ */
#include "common.h"

extern int D_800BD0B8; /* actually a pointer, loaded via $gp */

void func_8007E890(int arg)
{
    *(int *)((char *)&D_800BD0B8 + 0x184C) = arg;
    func_8007DFC4(4, arg, 0, 0);
}
