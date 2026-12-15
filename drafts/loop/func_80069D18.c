/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 84, built 80 (15 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80069D18(char *a0)
{
    short t;

    t = *(short *)(a0 + 8);
    if (t == 0)
    {
        *(unsigned short *)(a0 + 8) = *(unsigned short *)(a0 + 8) + 1;
    }
    else if (t != 1)
    {
        return;
    }

    *(int *)(a0 + 0x3C) = *(int *)(a0 + 0x3C) + 0x29D;

    t = *(short *)(a0 + 0x2C);
    if (t < -0x7FF)
    {
        return;
    }
    *(unsigned short *)(a0 + 0x2C) = *(unsigned short *)(a0 + 0x2C) - 0x20;
}
