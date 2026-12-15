/* z-ai/glm-5.3-flash, round 2 of 5: 15 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BD0B8;

int func_8007DDF4(int *s)
{
    unsigned t;

    t = (*(u32 *)s >> 4) & 7;

    switch (t)
    {
    case 0:
        func_8007DC3C(s, (char *)&D_800BD0B8 + 0x18);
        break;
    case 1:
        func_8007DD58(s);
        break;
    }

    return *(u32 *)s & 0xF;
}
