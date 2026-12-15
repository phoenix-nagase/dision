/* claude-opus-5-5, round 1 of 2: 5 word(s) differ */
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
    int a[2];
    int b[2];
    int t;

    t = func_80079B1C(arg, a, b) + 0xFFF7C000 - arg[1];
    if (t < 0)
        return t;
    return 0;
}
