/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 96, built 100 (25 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBA8;

int func_8002B528(void)
{
    int *p = D_800BCBA8;
    int v = p[0];

    if (v == 2) {
        if (p[1] == v)
            return 2;
        return 1;
    }
    if (v == 3) {
        if (p[1] == 0)
            return 3;
        return 1;
    }
    return v == 4;
}
