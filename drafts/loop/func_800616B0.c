/* claude-sonnet-5-5, round 4 of 7: size differs: retail 184, built 152 (43 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_800616B0(int *a0, int *a1, char *a2)
{
    int n;
    int v;

    gte_ldv0(a1);
    gte_mvmva(1, 0, 0, 0, 0);
    n = *a0;
    a0++;
    a2 -= 0x30;
    while (n > 0) {
        gte_ldv3c(a0);
        v = a0[3];
        a0 += 5;
        n -= 3;
        a2 += 0x30;
        gte_rtpt();
    }
    return (int)a2;
}
