/* z-ai/glm-5.3-flash, round 1 of 4: 12 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCBAC;
extern void *D_800BCBB4;

int func_8002BCA4(void)
{
    if (*(int *)((char *)D_800BCBAC + 0x20) == 0x40)
        return *(int *)((char *)D_800BCBB4 + 0x34);
    return 0;
}
