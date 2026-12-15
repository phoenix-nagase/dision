/* z-ai/glm-5.3-flash, round 3 of 6: 4 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    char pad0;
    unsigned char b;
    char pad1[2];
    short h4;
    short h6;
    char pad2[12];
} S_8002E84C;

int func_8002E84C(int idx, int *src, int shift)
{
    S_8002E84C *p;
    int v;

    if (idx == 0xFF)
        return idx;

    p = (S_8002E84C *)&D_800C5830[idx];

    p->b |= 0x10;

    v = *src << shift;
    v = 0x3FFF - v;
    if (v < 0)
        v = 0;
    if (v > 0x4000)
        v = 0x4000;
    v = (v * v) >> 14;

    p->h6 = (p->h4 * v) >> 14;
    p->h4 = p->h6;
    return idx;
}
