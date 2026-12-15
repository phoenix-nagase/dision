/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 112, built 116 (29 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern unsigned char D_800BCEDE; /* volatile: reloaded each iteration */
extern int D_800BCEF4[];

void func_8004BA0C(void)
{
    int i;
    int j;

    if (*(volatile unsigned char *)&D_800BCEDE != 0) {
        i = 0;
        j = 0;
        do {
            if (D_800BCEF4[j] & 1) {
                func_8004BA7C(i);
            }
            i++;
            j += 3;
        } while (i < *(volatile unsigned char *)&D_800BCEDE);
    }
}
