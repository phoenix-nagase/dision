/* claude-opus-5-5, round 2 of 2: MATCH, rejected by the host check: error: implicit declaration of function 'func_8002B588' [-Werror, */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

void *D_800BCBBC;

int func_8002CAE4(int a0)
{
    int *p = (int *)D_800BCBBC;

    if (p[0x174 / 4] == a0 && p[0] < p[1] && p[0x148 / 4] == 0 &&
        (func_8002B588() & 0x81000000) == 0x81000000)
    {
        return func_8002B59C();
    }
    return -1;
}
