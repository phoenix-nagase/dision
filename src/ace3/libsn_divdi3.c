#include "common.h"

extern unsigned long long __udivmoddi4(unsigned long long, unsigned long long, unsigned long long *);

typedef union {
    struct { u32 low, high; } words;
    unsigned long long bits;
} DoubleWord;

/* Propagate the borrow from the low word, including at the signed limit. */
static inline unsigned long long negateWords(unsigned long long value)
{
    DoubleWord x, result;

    x.bits = value;

    result.words.low = -x.words.low;
    result.words.high = -x.words.high - (result.words.low != 0);
    return result.bits;
}

long long __divdi3(long long a, long long b)
{
    DoubleWord x, y, quotient;
    int negative = 0;

    x.bits = a;
    y.bits = b;
    if ((int)x.words.high < 0) {
        negative = ~negative;
        x.bits = negateWords(x.bits);
    }
    if ((int)y.words.high < 0) {
        negative = ~negative;
        y.bits = negateWords(y.bits);
    }
    quotient.bits = __udivmoddi4(x.bits, y.bits, 0);
    if (negative)
        quotient.bits = negateWords(quotient.bits);
    return quotient.bits;
}
