/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

void func_800FD634(void)
{
    *(char *)(*(volatile int *)&D_80112DC4 + 0x7C) = 0;
    *(char *)(*(volatile int *)&D_80112DC4 + 0x7D) = 0;

    {
        int flags = D_800BCE60[0x96C];

        if (flags & 0x20)
        {
            *(short *)(D_800BCE60 + 0x38C) = 0x3B;
        }
        else if (flags & 0x8)
        {
            *(short *)(*(volatile int *)&D_80112DC4 + 0x1C6) = 0x3;
        }
    }
}
