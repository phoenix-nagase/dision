/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 92, built 104 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_80031E08(int a0)
{
    int t;

    t = -a0 >> 12;
    if (t < 0) t = 0;
    if (t > 55000) t = 55000;
    return 231795 - t * 30873 / 32768;
}
