/* claude-sonnet-5-5, round 1 of 4: 23 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD0B8;

void func_8007DBC4(int *arg)
{
    int *p;
    int base;
    int n, m, t, a3;
    int *s;

    p = (int *)arg[0];
    base = arg[1];
    n = p[4];
    m = p[0x814];
    p[1] = base;
    a3 = *(volatile int *)&p[1];
    D_800BD0B8 = p;
    p[0x406] = 0;
    p[0x613] = -1;
    p[2] = base + (((unsigned)m >> 2) << 2) - 0x40;
    if (n >= 0) {
        p[4] = a3 + n;
    }
    s = D_800BD0B8;
    t = s[3];
    if ((~t & 0x80000000) != 0) {
        s[3] = a3 + t;
    }
}
