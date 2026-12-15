/* z-ai/glm-5.3-flash, round 4 of 7: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_80076AC0(char *p)
{
    int a, b;

    if (*(int *)(p + 4) >= 0)
    {
        a = *(short *)(p + 0x10) - 0x71C;
        if (a < 0)
            a = -a;
        if (a < 0xE4)
        {
            b = *(short *)(p + 0x14);
            if (b < 0)
                b = -b;
            return b < 0x1C8;
        }
    }
    return 0;
}
