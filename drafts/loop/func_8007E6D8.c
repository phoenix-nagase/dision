/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 72, built 80 (18 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007E6D8(int *src, int *dst)
{
    int w0 = src[0];

    if (w0 & 0x4000)
    {
        return;
    }

    dst[0] = w0;
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
}
