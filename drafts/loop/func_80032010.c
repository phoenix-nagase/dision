/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 48, built 52 (12 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCEAC; /* actually a pointer to a struct; field at 0x248 */

int func_80032010(int arg)
{
    return func_80054EBC(((int *)D_800BCEAC)[arg + 0x92]);
}
