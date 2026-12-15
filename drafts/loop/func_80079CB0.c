/* claude-sonnet-5-5, round 3 of 6: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_80079B1C();

int func_80079CB0(int *arg)
{
    int v[4];
    int t;

    t = func_80079B1C(arg, v, v + 2) + 0xFFF7C000 - arg[1];
    if (t >= 0)
        return t;
    return 0;
}
