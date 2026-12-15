#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

s32 func_8003EC0C(VECTOR *arg0, s16 *arg1, u16 *arg2)
{
    s32 x = (arg0->vx >> 23) + 0x80;
    s32 z = (-arg0->vz >> 23) + 0x80;

    if (x >= 0x100)
        x = 0xFF;
    if (x < 0)
        x = 0;
    if (z >= 0x100)
        z = 0xFF;
    if (z < 0)
        z = 0;
    arg1[0] = x - arg2[0];
    arg1[1] = z - arg2[1];
    if (arg1[0] < 0 || arg1[1] < 0)
        return -1;
    if (arg1[0] < 0x80 && arg1[1] < 0x80)
        return 0;
    return -1;
}
