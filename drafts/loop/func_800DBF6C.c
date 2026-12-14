/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 120, built 116 (28 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern void *D_800DD9DC;

void func_800DBF6C(short arg0, short arg1, int a2, int a3)
{
    char *p;

    p = (char *)D_800DD9DC;
    *(short *)(p + 0x50) = arg0;
    if (a2 == 1) {
        *(int *)(p + 0x54) |= 0x1;
    } else {
        *(int *)(p + 0x54) &= ~0x2;
    }

    if (a3 == 1) {
        p = (char *)D_800DD9DC;
        *(int *)(p + 0x54) |= 0x4;
    } else {
        p = (char *)D_800DD9DC;
        *(int *)(p + 0x54) &= ~0x4;
    }
}
