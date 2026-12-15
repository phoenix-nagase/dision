/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 148, built 152 (32 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8006E7E0(int a0, short *a1)
{
    int m;
    int x, y, z;

    if (a0 > 0x14FFF)
        m = 0x1000;
    else
        m = a0 / 12;

    x = a1[2] * m / 4096;
    y = a1[3] * m / 4096;
    z = a1[4] * m / 4096;

    a1[2] = x;
    a1[3] = y;
    a1[4] = z;
}
