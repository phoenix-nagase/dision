/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 120, built 124 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *volatile D_800BD0B8;

void func_8007DBC4(int *arg)
{
    int *p;
    int *s;
    int v, n, m;

    p = *(int **)arg;
    v = arg[1];
    n = p[4];
    m = p[0x814];
    p[1] = v;
    D_800BD0B8 = p;
    p[0x406] = -1;
    p[0x613] = -1;
    p[2] = v + ((m >> 2) << 2) - 0x40;
    m = 0x80000000;
    if (n >= 0) {
        p[4] = v + n;
    }
    s = D_800BD0B8;
    n = s[3];
    v = ~n & m;
    if (v != 0) {
        s[3] = v + n;
    }
}
