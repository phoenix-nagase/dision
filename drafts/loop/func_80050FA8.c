/* z-ai/glm-5.3-flash, round 5 of 7: 3 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

void func_80050FA8(int *a0, unsigned char *a1)
{
    struct S4 { int f0, f1, f2, f3; };
    struct S2 { int f0, f1; };

    *(unsigned char *)((int)a0 + 0x63) = a1[1];

    *(struct S4 *)((int)a0 + 0x68) = *(struct S4 *)((int)a1 + 0x8);
    *(struct S2 *)((int)a0 + 0x78) = *(struct S2 *)((int)a1 + 0x18);

    if ((unsigned)(*(unsigned char *)((int)a0 + 0x63) - 0x32) < 2)
    {
        /* volatile keeps this store out of the branch delay slot */
        *(volatile unsigned char *)((int)a0 + 0x61) = 9;
        return;
    }
    *(unsigned char *)((int)a0 + 0x61) = 0;
}
