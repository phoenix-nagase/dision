/* z-ai/glm-5.3-flash, round 5 of 7: 9 word(s) differ */
#include "common.h"

extern int * volatile D_80112DC4; /* pointer variable, re-read each iteration */
void func_800E22E4(int, int);

void func_800E23FC(void)
{
    int i, j;
    int mask = 1;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 0x20; j++) {
            if (((int *)D_80112DC4)[i] & (mask << j))
                func_800E22E4(j, i);
        }
    }
}
