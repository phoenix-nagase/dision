/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 84, built 80 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char *D_800BCB84;

int func_80026754(unsigned char c)
{
    int n = *(int *)(D_800BCB84 + 0xC4);
    unsigned char *q = *(unsigned char **)(D_800BCB84 + 0xC8);
    int i;

    for (i = 0; i < n; i++, q += 3)
    {
        if (*q == c)
            return q[2];
    }
    return 0;
}
