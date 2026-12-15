/* z-ai/glm-5.3-flash, round 3 of 6: 16 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80069D88(char *p)
{
    char *s0 = p;
    char *s1;

    if (*(volatile int *)s0 & 4)
    {
        s0 = s0 + 0x1C;
        func_80080F10(s0, 0);
        func_8002F3C0(0x25, s0, 0);
    }
    else
    {
        s1 = s0 + 0x1C;
        func_80080F10(s1, 0);
        if ((*(volatile int *)(s0 + 0x70) & 0x3F) < 2)
        {
            func_8002F3C0(0x1C, s1, 0);
        }
    }
}
