/* z-ai/glm-5.3-flash, round 4 of 7: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

/* Declared as tentative definitions (like D_800BCE60 in the header) so they
   land in small data and are reached with %gp_rel at -G8. */
int *D_800BCFA8;
int D_800BCFAC;

void func_8003C650(void)
{
    D_800BCFA8[5] = 0;
    D_800BCFA8[4] = 0;
    D_800BCFA8[3] = 0;
    D_800BCFA8[2] = 0;
    D_800BCFA8[6] = 0;
    D_800BCFAC = D_800BCFA8[((int *)D_800BCE60)[1]];
}
