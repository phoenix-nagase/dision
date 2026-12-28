#include "common.h"

/* Bit length of the highest nonzero byte during divisor normalization. */
const u8 divByteWidths[256] = {
    0, 1, 2, 2,
    [4 ... 7] = 3,
    [8 ... 15] = 4,
    [16 ... 31] = 5,
    [32 ... 63] = 6,
    [64 ... 127] = 7,
    [128 ... 255] = 8,
};

typedef unsigned long long U64;
typedef union {
    U64 bits;
    struct { u32 low, high; } words;
} DivPair;

/* Select the highest byte before indexing the byte-width table. */
#define LEADING_ZEROS(x) ({ \
    u32 offset; \
    u32 value = (x); \
    offset = (x) < 65536 ? ((x) < 256 ? 0 : 8) : ((x) < 0x1000000 ? 16 : 24); \
    32 - (divByteWidths[value >> offset] + offset); \
})

/* Compute two base-65536 digits with up to two corrections per digit. */
#define DIGIT(q, rem, carry, limb, divisor) { \
    q = (carry) / hi; \
    rem = (carry) % hi; \
    product = q * lo; \
    rem = (rem << 16) | (limb); \
    if (rem < product) { \
        q--; \
        rem += divisor; \
        if (rem >= divisor && rem < product) { \
            q--; \
            rem += divisor; \
        } \
    } \
    rem -= product; \
}

/* The final division uses t0 for the low quotient digit instead of the
 * divisor limb. Keep its lifetime separate from the following product. */
/* FAKE(asm): GCC 2.6.3 returns the last low digit in t0. */
#define WIDE_DIGIT register u32 q0 __asm__("$8")
#define DIVIDE(q, r, top, bottom, d, lowreg, digit) { \
    u32 hi = (d) >> 16; \
    /* FAKE(asm): keep the divisor limb in t0 or t4 for both products. */ \
    register u32 lo __asm__(lowreg) = (d) & 65535; \
    u32 q1; \
    digit; \
    u32 r1, r0, product; \
    DIGIT(q1, r1, top, (bottom) >> 16, d); \
    DIGIT(q0, r0, r1, (bottom) & 65535, d); \
    q = (q1 << 16) | q0; \
    r = r0; \
}

#define SUBPAIR(high, low, h, l) { \
    u32 difference = (low) - (l); \
    (high) = (high) - (h) - (difference > (low)); \
    (low) = difference; \
}

U64 __udivmoddi4(U64 numerator, U64 denominator, U64 *remainder)
{
    DivPair u, v, q;
    /* FAKE(asm): all remainder paths share t6 and t7 before the store. */
    register DivPair r __asm__("$14");
    u32 d0, d1, n0, n1, n2;
    u32 qh, ql;
    int shift, other;

    u.bits = numerator;
    v.bits = denominator;
    d0 = v.words.low;
    d1 = v.words.high;
    n0 = u.words.low;
    n1 = u.words.high;
    if (!d1) {
        if (d0 > n1) {
            shift = LEADING_ZEROS(d0);
            if (shift) {
                d0 <<= shift;
                n1 = (n1 << shift) | (n0 >> (32 - shift));
                n0 <<= shift;
            }
            DIVIDE(ql, n0, n1, n0, d0, "$8", u32 q0);
            qh = 0;
        } else {
            /* A zero denominator takes the PSX divide trap. */
            if (!d0)
                d0 = 1U / d0;
            shift = LEADING_ZEROS(d0);
            if (!shift) {
                n1 -= d0;
                qh = 1;
            } else {
                other = 32 - shift;
                d0 <<= shift;
                n2 = n1 >> other;
                n1 = (n1 << shift) | (n0 >> other);
                n0 <<= shift;
                /* FAKE(asm): finish normalizing both words before starting division. */
                __asm__ ("" : "=r"(n2) : "0"(n2), "r"(n1), "r"(d0));
                DIVIDE(qh, n1, n2, n1, d0, "$8", u32 q0);
            }
            DIVIDE(ql, n0, n1, n0, d0, "$8", u32 q0);
        }
        if (remainder) {
            r.words.low = n0 >> shift;
            r.words.high = 0;
            *remainder = r.bits;
        }
    } else if (d1 > n1) {
        qh = ql = 0;
        if (remainder) {
            r.words.low = n0;
            r.words.high = n1;
            *remainder = r.bits;
        }
    } else {
        shift = LEADING_ZEROS(d1);
        if (!shift) {
            if (n1 > d1 || n0 >= d0) {
                ql = 1;
                SUBPAIR(n1, n0, d1, d0);
            } else {
                ql = 0;
            }
            qh = 0;
            if (remainder) {
                r.words.low = n0;
                r.words.high = n1;
                *remainder = r.bits;
            }
        } else {
            u32 m0, m1;

            other = 32 - shift;
            d1 = (d1 << shift) | (d0 >> other);
            d0 <<= shift;
            n2 = n1 >> other;
            n1 = (n1 << shift) | (n0 >> other);
            n0 <<= shift;
            /* FAKE(asm): finish normalizing both words before starting division. */
            __asm__ ("" : "=r"(n2) : "0"(n2), "r"(n1), "r"(d0));
            DIVIDE(ql, n1, n2, n1, d1, "$12", WIDE_DIGIT);

            /* FAKE(asm): read the full unsigned product low word first. */
            __asm__ ("multu %2,%3\n\tmflo %0\n\tmfhi %1"
                     : "=r"(m0), "=r"(m1) : "r"(ql), "r"(d0) : "hi", "lo");
            /* FAKE(asm): keep the high word in a3 for the correction test. */
            __asm__ ("" : : "r"(m1));
            if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                ql--;
                SUBPAIR(m1, m0, d1, d0);
            }
            qh = 0;
            if (remainder) {
                SUBPAIR(n1, n0, m1, m0);
                r.words.low = (n1 << other) | (n0 >> shift);
                r.words.high = n1 >> shift;
                *remainder = r.bits;
            }
        }
    }
    q.words.low = ql;
    q.words.high = qh;
    return q.bits;
}
