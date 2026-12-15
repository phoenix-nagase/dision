/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 148, built 156 (34 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

struct Q { int v[4]; };

struct Ent {
    char pad0[0x3E];
    unsigned char f3E;
    unsigned char f3F;
    char pad40[0x21];
    unsigned char f61;
    char pad62;
    unsigned char f63;
    char pad64[4];
    struct Q f68;
};

struct Tbl {
    char pad[8];
    struct Q dat;
};

extern char *D_800BCEC0;
extern struct Tbl *D_800BCE5C[];

void func_8004F034(int a0)
{
    struct Ent *s0;
    struct Tbl *t;

    s0 = (struct Ent *)(D_800BCEC0 + ((a0 * 3) * 8 - a0) * 8);
    t = D_800BCE5C[s0->f3F];
    if (s0->f3E == 0)
        s0->f3E = 1;
    s0->f68 = t->dat;
    func_800505DC(a0, &s0->f68);
    s0->f63 = 4;
    s0->f61 = 6;
}
