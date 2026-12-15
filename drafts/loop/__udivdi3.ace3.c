/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern unsigned long long __udivmoddi4(unsigned long long, unsigned long long, unsigned long long *);

unsigned long long __udivdi3(unsigned long long a, unsigned long long b)
{
    return __udivmoddi4(a, b, 0);
}
