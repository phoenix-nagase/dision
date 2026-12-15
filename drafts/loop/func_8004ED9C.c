/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 204, built 196 (46 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEC0;
extern void *D_800BCE5C[];

void func_8004ED9C(int idx)
{
    char *s0 = (char *)D_800BCEC0 + idx * 184;
    unsigned char t = *(unsigned char *)(s0 + 0x3F);
    void *a1 = D_800BCE5C[t];
    long long tmp;

    if (*(unsigned char *)(s0 + 0x3E) == 0)
        *(unsigned char *)(s0 + 0x3E) = 1;

    *(int *)(s0 + 0x68) = *(int *)(a1 + 8) + *(int *)(a1 + 0x38);
    *(int *)(s0 + 0x6C) = *(int *)(a1 + 0xC) + *(int *)(a1 + 0x3C);
    *(int *)(s0 + 0x70) = *(int *)(a1 + 0x10) + *(int *)(a1 + 0x40);

    tmp = *(long long *)(a1 + 0x18);
    *(long long *)(s0 + 0x78) = tmp;

    func_800505DC(idx, s0 + 0x68);

    *(unsigned char *)(s0 + 0x63) = 4;
    *(unsigned char *)(s0 + 0x61) = 4;
}
