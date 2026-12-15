/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 148, built 144 (32 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8006E874(int n, s16 *p)
{
    int scale;
    int y, z, x;

    if (n > 0x14FFF)
        scale = 0x1000;
    else
        scale = n / 12;

    y = p[1];
    z = p[2];
    x = p[0];

    y = y * scale / 4096;
    z = z * scale / 4096;
    x = x * scale / 4096;

    p[1] = y;
    p[2] = z;
    p[0] = x;
}
