#include "common.h"
#include "psyq/libgte.h"

MATRIX *TransMatrix(MATRIX *m, VECTOR *v)
{
    /* FAKE(asm): load all three components into t0 through t2 before storing. */
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");

    x = v->vx;
    y = v->vy;
    z = v->vz;
    m->t[0] = x;
    m->t[1] = y;
    m->t[2] = z;
    /* FAKE(asm): keep the base in a0 through the stores and copy to v0
     * before the return, leaving its delay slot empty. */
    __asm__ volatile("" : : "r"(m) : "memory", "$2");
    __asm__ volatile("" : "=r"(m) : "0"(m));
    return m;
}
