/* claude-sonnet-5-5, round 2 of 5: 4 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern u8 D_800DD7B0[];
extern char *D_800DD798[];

char *func_800D5C2C(u8 a0)
{
    int i = D_800DD7B0[D_800DDA48->f2FC[a0]->f113];
    return D_800DD798[i];
}
