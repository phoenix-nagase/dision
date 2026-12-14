/* z-ai/glm-5.3-flash, round 5 of 7: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

int func_80027C24(char c, char **p)
{
    int r = c;
    char *q = *p;
    *q = r;
    *p = q + 1;
    return r;
}
