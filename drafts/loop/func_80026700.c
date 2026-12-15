/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 84, built 80 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern void *D_800BCB84;

int func_80026700(char c)
{
    char *base = (char *)D_800BCB84;
    int n = *(int *)(base + 0xC4);
    char *p = *(char **)(base + 0xC8);
    int i;

    for (i = 0; i < n; i++) {
        if (p[0] == c)
            return p[1];
        p += 3;
    }
    return 0;
}
