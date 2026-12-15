/* z-ai/glm-5.3-flash, round 3 of 6: 9 word(s) differ (3 of them relocations to the wrong address) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_80112DF0;

int func_800E2794(int a0, int a1)
{
    if (func_800AF358(*(int *)(*(char * volatile *)&D_80112DF0 + 4)) == 1)
    {
        *(char *)(*(char * volatile *)&D_80112DF0 + a0 + 0x34C) = a1;
        return 0;
    }
    if (func_800AF358(*(int *)(*(char * volatile *)&D_80112DF0 + 8)) == 1)
    {
        *(char *)(*(char * volatile *)&D_80112DF0 + a0 + 0x34C) = a1;
        return 1;
    }
    if (func_800AF358(*(int *)(*(char * volatile *)&D_80112DF0 + 0xC)) == 1)
    {
        *(char *)(*(char * volatile *)&D_80112DF0 + a0 + 0x34C) = a1;
        return 2;
    }
    if (func_800AF358(*(int *)(*(char * volatile *)&D_80112DF0 + 0x10)) == 1)
    {
        *(char *)(*(char * volatile *)&D_80112DF0 + a0 + 0x34C) = a1;
        return 3;
    }
    return -1;
}
