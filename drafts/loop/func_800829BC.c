/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 128, built 132 (23 word(s) differ word by word) */
#include "common.h"

extern int *D_800BCE60;

void func_800829BC(void *a0, void *a1, int a2)
{
    if (a2 == 1) {
        if (*(short *)((int)D_800BCE60 + 0x38C) != 0x2A) {
            a2 = 10;
        }
    }
    func_8007ED9C(6, a0, a1);
    *(char *)(func_800827E0(a0, a1, a2) + 2) = (char)a2;
}
