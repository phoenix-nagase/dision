/* z-ai/glm-5.3-flash, round 3 of 6: 3 word(s) differ */
#include "common.h"

typedef struct {
    char pad0[0x14C];
    char *f14C;
    char pad1[0x50];
    int f1A0;
} S_800ECBEC;

extern void *D_80112DFC;

void func_800ECBEC(void *t)
{
    S_800ECBEC *p;
    int i = 0;

    if (((S_800ECBEC *)D_80112DFC)->f1A0 <= 0)
        return;

    p = (S_800ECBEC *)D_80112DFC;
    {
        int *q;

        do {
            i++;
            q = (int *)p->f14C;
            *q = (*q & 0xFF000000) | (*(int *)t & 0xFFFFFF);
            *(int *)t = (*(int *)t & 0xFF000000) | ((int)p->f14C & 0xFFFFFF);
            p->f14C = p->f14C + 0x28;
        } while (i < p->f1A0);
    }
}
