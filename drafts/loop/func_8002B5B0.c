/* claude-opus-5-5, round 2 of 2: size differs: retail 76, built 84 (18 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

typedef struct {
    int mask;
    struct { int a[4]; } e[32];
} UnkBCBB0;

extern unsigned char *D_800BCBAC;
extern UnkBCBB0 *D_800BCBB0;

void *func_8002B5B0(void)
{
    unsigned int c;
    int bit;
    UnkBCBB0 *base;

    c = D_800BCBAC[0x1D];
    if (c < 0x20) {
        bit = 1;
        base = D_800BCBB0;
        bit = bit << c;
        if (base->mask & bit)
            return &base->e[c];
    }
    return 0;
}
