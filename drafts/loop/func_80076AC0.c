/* claude-opus-5-5, round 2 of 2: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_80076AC0(char *p)
{
    int x, y;
    int r = 0;

    if (*(int *)(p + 4) >= 0) {
        x = *(short *)(p + 0x10);
        y = *(short *)(p + 0x14);
        if (abs(x - 0x71C) < 0xE4)
            return abs(y) < 0x1C8;
        return 0;
    }
    return r;
}
