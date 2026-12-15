/* claude-opus-5-5, round 2 of 2: MATCH, rejected by the host check: error: implicit declaration of function 'func_8007EFBC' [-Werror, */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int *D_800BCF90;

void func_80090110(int x)
{
    int *p;

    p = D_800BCF90;
    p[0x394C / 4] = x;
    p[0x3948 / 4] = 1;
    func_8007EFBC(x & 0xF, x >> 16);
}
