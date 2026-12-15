/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_8007DF28(int);

void func_8007EFBC(int a0, int a1)
{
    int *p;
    int v;
    int m1;
    int m2;

    p = (int *)func_8007DF28(1);
    v = *p & -0x10 | 0x1;
    v = (v & -0x71 | 0x30) & -0x181;
    m1 = (a0 & 0xFF) << 9;
    m2 = (a1 & 0xFFF) << 17;
    v = (v & 0xFFFE01FF | m1) & 0xE001FFFF | m2;
    *p = v;
}
