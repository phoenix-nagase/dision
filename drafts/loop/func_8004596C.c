/* z-ai/glm-5.3-flash, round 5 of 7: 17 word(s) differ */
#include "common.h"

extern int D_800C6FD0[];
extern char D_800C70D0[];
extern int * volatile D_800BCE5C; /* reloaded inside the loop in the target */
extern void func_80038320(int);

void func_8004596C(void)
{
    int i;

    for (i = 2; i < 0x20; i++) {
        if (D_800C6FD0[i] & 2)
            func_80038320(i);
    }
    for (i = 2; i < 0x40; i++) {
        if (D_800C6FD0[i] & 4) {
            D_800C70D0[i] = 0;
            D_800C6FD0[i] &= ~4;
            D_800BCE5C[i] &= ~0x4000;
        }
    }
}
