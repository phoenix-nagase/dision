/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 152, built 128 (38 word(s) differ word by word) */
#include "common.h"

extern unsigned long long __udivmoddi4(unsigned long long, unsigned long long, unsigned long long *);

long long __divdi3(long long a, long long b)
{
    int c = 0;
    long long w;

    if (a < 0) {
        c = ~c;
        a = -a;
    }
    if (b < 0) {
        c = ~c;
        b = -b;
    }
    w = __udivmoddi4(a, b, 0);
    if (c)
        w = -w;
    return w;
}
