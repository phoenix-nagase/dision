/* claude-sonnet-5-5, round 4 of 7: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_80031E08(int a0)
{
    int k;
    int r;
    a0 = -a0 >> 12;
    if (a0 < 0) a0 = 0;
    if (a0 > 55000) a0 = 55000;
    k = 30873;
    r = a0 * k;
    return 232307 - r / 55000;
}
