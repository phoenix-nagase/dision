/* z-ai/glm-5.3-flash, round 1 of 4: 1 word(s) differ */
#include "common.h"

extern struct { int pad[17]; short f1C6; } *D_80112DC4;
extern struct { int pad[17]; int f44; } *D_800BCE60;

void func_800CED08(void)
{
    if (D_800BCE60->f44 != 1)
    {
        D_80112DC4->f1C6 = 3;
    }
}
