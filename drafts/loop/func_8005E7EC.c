/* claude-sonnet-5-5, round 1 of 4: size differs: retail 716, built 600 (177 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8005E7EC(int arg0, int arg1, int arg2)
{
    long long d, r, e, dummy;
    int a, res;

    d = (long long)(arg0 - arg1) * 0x1000000;
    d = d / arg0;
    d = d * arg2;
    d = d / arg1;
    r = 0x100000000LL / d;
    a = (int)r;
    if ((unsigned)(a + 0x8000) > 0xFFFF) {
        if (a > 0)
            a = 0x7FFF;
        else
            a = -0x8000;
        dummy = ((long long)(-a) << 16) * arg2 / arg0;
        e = ((long long)a << 16) * arg2 / arg1;
        e = 0x1000000 - e;
    } else {
        e = ((long long)(-a) << 16) * arg2 / arg0;
    }
    if (e > 0x7FFFFFFFLL)
        res = 0x7FFFFFFF;
    else if (e < -0x7FFFFFFFLL)
        res = 0x80000001;
    else
        res = (int)e;
    gte_ldDQA(a);
    gte_ldDQB(res);
}
