/* z-ai/glm-5.3-flash, round 1 of 4: 22 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEC0;

void func_8004FB28(int idx)
{
    char *a = (char *)D_800BCEC0 + idx * 184;

    if (a[0x3E] == 0) {
        a[0x3E] = 1;
        a[0x63] = 0x1E;
    } else if ((*(int *)a & 0x400000) == 0) {
        a[0x3D] = 0xFF;
    }

    if (a[0x64] == 0) {
        a[0x61] = 2;
    } else {
        a[0x61] = 0;
    }
}
