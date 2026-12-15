/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 128, built 124 (25 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;

int func_80068454(int a0, int a1, short a2, short a3)
{
    char *base = D_800BD080;
    int mask = *(int *)(base + 0x33E0);
    int i;

    if (mask != -1)
    {
        i = mask & 1;
        if (i)
        {
            i = 1;
            do
            {
                i++;
            } while (mask & (1 << i));
            i--;
        }
        mask |= 1 << i;
        *(int *)(base + 0x33E0) = mask;
        *(short *)(base + 0x33E4 + i * 12) = a3;
        *(short *)(base + 0x33E6 + i * 12) = a2;
        *(int *)(base + 0x33E8 + i * 12) = a1;
        *(int *)(base + 0x33EC + i * 12) = a0;
    }
    return 0;
}
