#include "common.h"
#include "psyq/libgte.h"

/* FAKE(asm): the SDK uses unsigned MULTU even for negative inputs.
 * GCC generates the read from LO. Only the low 32 bits are scaled. */
#define SCALE_PRODUCT(a, b) __asm__ ("multu %1,%2" : "=l"(a) : "r"(a), "r"(b) : "hi")

/* FAKE(asm): preserve the low-half mask before sign extension. */
#define SCALE_LOW(factor)                       \
    lo = word & 0xFFFF;                         \
    __asm__ ("" : "=r"(lo) : "0"(lo));          \
    lo = (s16)lo;                               \
    SCALE_PRODUCT(lo, factor);                  \
    lo >>= 12

#define SCALE_PAIR(index, first, second)        \
    do {                                        \
        word = packed[index];                   \
        SCALE_LOW(first);                       \
        lo &= 0xFFFF;                           \
        hi = (s32)word >> 16;                   \
        SCALE_PRODUCT(hi, second);              \
        hi >>= 12;                              \
        lo |= (u32)hi << 16;                    \
        packed[index] = lo;                     \
    } while (0)

MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v)
{
    /* FAKE(asm): t0-t2 unpack each word, t3-t5 hold the column factors. */
    register u32 word __asm__("$8");
    register s32 lo __asm__("$9");
    register s32 hi __asm__("$10");
    register u32 x __asm__("$11") = v->vx;
    register u32 y __asm__("$12") = v->vy;
    register u32 z __asm__("$13") = v->vz;
    /* FAKE(expr): finish each packed store before the next load. */
    volatile u32 *packed = (u32 *)m;

    /* FAKE(asm): sample all three scales before updating the matrix. */
    __asm__ ("" : : "r"(x), "r"(y), "r"(z) : "memory");
    SCALE_PAIR(0, x, y);
    SCALE_PAIR(1, z, x);
    SCALE_PAIR(2, y, z);
    SCALE_PAIR(3, x, y);

    /* The ninth element also overwrites the following pad halfword. */
    word = packed[4];
    SCALE_LOW(z);
    packed[4] = lo;
    /* FAKE(asm): copy the return pointer in the delay slot. */
    __asm__ volatile("" : : "r"(m) : "memory", "$2");
    return m;
}
