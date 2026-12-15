/* z-ai/glm-5.3-flash, round 1 of 4: 14 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_80079CB0(char *arg)
{
    int local1;
    int local2;
    int r;

    r = func_80079B1C(arg, &local1, &local2);
    r = r + 0xFFF7C000 - *(int *)(arg + 4);
    if (r < 0)
        return 0;
    return r;
}
