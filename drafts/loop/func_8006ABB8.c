/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 124, built 128 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BD080[];

void func_8006ABB8(void)
{
    char *base;
    int mask;
    char *p;
    int i;

    base = D_800BD080;
    mask = *(int *)(base + 0x1548);
    if (mask != 0)
    {
        p = base + 0xEC;
        for (i = 0; i < 0x20; i++, p += 0xA4)
        {
            if (!(mask & (1 << i)))
            {
                *(int *)(p - 8) += *(int *)(p + 0x14);
                *(int *)(p - 4) += *(int *)(p + 0x18);
                *(int *)(p + 0) += *(int *)(p + 0x1C);
            }
        }
    }
}
