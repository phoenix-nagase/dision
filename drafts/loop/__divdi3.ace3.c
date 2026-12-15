/* claude-opus-5-5, round 2 of 2: size differs: retail 152, built 148 (3 word(s) differ word by word) */
#include "common.h"

extern unsigned long long __udivmoddi4(unsigned long long, unsigned long long, unsigned long long *);

typedef union {
    struct { unsigned int low; int high; } s;
    long long ll;
} DIunion_divdi3;

long long __divdi3(long long u, long long v)
{
    int c = 0;
    DIunion_divdi3 uu, vv;
    long long w;

    uu.ll = u;
    vv.ll = v;

    if (uu.s.high < 0) {
        DIunion_divdi3 t1, t2;
        c = ~c;
        t2.ll = uu.ll;
        t1.s.low = -t2.s.low;
        t1.s.high = -t2.s.high - ((unsigned int)t1.s.low > 0);
        uu.ll = t1.ll;
    }
    if (vv.s.high < 0) {
        DIunion_divdi3 t1, t2;
        c = ~c;
        t2.ll = vv.ll;
        t1.s.low = -t2.s.low;
        t1.s.high = -t2.s.high - ((unsigned int)t1.s.low > 0);
        vv.ll = t1.ll;
    }

    w = __udivmoddi4(uu.ll, vv.ll, (unsigned long long *)0);
    if (c) {
        DIunion_divdi3 t1, t2;
        t2.ll = w;
        t1.s.low = -t2.s.low;
        t1.s.high = -t2.s.high - ((unsigned int)t1.s.low > 0);
        w = t1.ll;
    }

    return w;
}
