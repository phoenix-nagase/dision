/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 72, built 76 (17 word(s) differ word by word) */
#include "common.h"

struct S_800E4518 {
    unsigned char pad[0x113];
    unsigned char b113;
    char pad2[0x2FC - 0x114];
    struct S_800E4518 *p2FC;
};

extern struct S_800E4518 **D_80112DF0;
extern unsigned char D_8010B178[];
extern int D_8010B160[];

int func_800E4518(int a0)
{
    struct S_800E4518 *p;
    unsigned char b;

    a0 &= 0xFF;
    p = D_80112DF0[a0]->p2FC;
    b = p->b113;
    return D_8010B160[D_8010B178[b]];
}
