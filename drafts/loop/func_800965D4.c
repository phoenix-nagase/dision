/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 92, built 84 (20 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_800965D4(short *a0)
{
    int v1;

    if (a0[0] < -160)
        v1 = 1;
    else if (a0[0] >= 161)
        v1 = 2;
    else
        v1 = 0;

    if (a0[1] < -120)
        v1 |= 4;
    else if (a0[1] >= 121)
        v1 |= 8;

    return v1;
}
