/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 148, built 156 (38 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80062828(int *a0, short *a1)
{
    int n;
    short *a3;

    a3 = a1 - 6;
    a1 += 0x147;
    n = *a0;
    a0 += 1;
    do {
        gte_ldv3c((long *)a0);
        gte_rtpt();
        a0 += 5;
        n -= 3;
        a3 += 6;
        a1 += 3;
        gte_stsxy3c(a3);
        gte_stsz3(a1);
    } while (n > 0);
}
