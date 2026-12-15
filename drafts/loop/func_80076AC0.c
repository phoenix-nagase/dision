/* claude-sonnet-5-5, round 5 of 7: 3 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_80076AC0(char *p)
{
    int x, y, t;

    if (*(int *)(p + 4) < 0)
        return 0;
    x = *(short *)(p + 0x10);
    y = *(short *)(p + 0x14);
    x -= 0x71C;
    if (x < 0)
        x = -x;
    if (x < 0xE4)
    {
        t = y;
        if (t < 0)
            t = -t;
        return t < 0x1C8;
    }
    return 0;
}
