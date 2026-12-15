/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 76, built 88 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char *D_800BCBAC;
extern char *D_800BCBB0;

char *func_8002B5B0(void)
{
    unsigned char c;
    char *base;

    c = *(unsigned char *)(D_800BCBAC + 0x1D);
    if (c >= 0x20)
        return 0;
    base = D_800BCBB0;
    if (*(int *)base & (1 << c))
        return base + (c << 4) + 4;
    return 0;
}
