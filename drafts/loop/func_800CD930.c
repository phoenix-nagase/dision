/* claude-opus-5-5, round 2 of 2: 3 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern int D_800DDA20;
extern int D_800DDA24;
extern int D_800DDA2C;

int func_800CD930(unsigned int size)
{
    unsigned int n;
    int v;

    n = (size + 3) >> 2;
    n <<= 2;
    v = D_800DDA20;
    D_800DDA24 = v;
    D_800DDA20 = v + n;
    D_800DDA2C = D_800DDA2C + n;
    return v;
}
