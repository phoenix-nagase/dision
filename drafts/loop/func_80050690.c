/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 104, built 96 (26 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

typedef struct {
    int f4;
    int f8;
} S_80050690;

extern struct {
    char pad[0x18];
    S_80050690 *unk18;
} D_800BCEF8[];

void func_80050690(int i, int *a1)
{
    S_80050690 *p;

    p = D_800BCEF8[i].unk18;
    if (a1[1] < p->f8)
        a1[1] = p->f8;

    p = D_800BCEF8[i].unk18;
    if (a1[1] < p->f4)
        a1[1] = p->f4;
}
