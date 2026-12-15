/* z-ai/glm-5.3-flash, round 1 of 4: 16 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern void **D_800BCE5C;
extern void *D_800BCEC0;

int func_80044034(int idx)
{
    void *p = D_800BCE5C[idx];
    char *q = (char *)D_800BCEC0 + idx * 56;
    short v;

    v = -*(unsigned short *)((char *)p + 0x1C);
    *(short *)(q + 0x84) = v;
    if (v != 0)
        return 1;
    v = -*(unsigned short *)((char *)p + 0x18);
    *(short *)(q + 0x80) = v;
    return v != 0;
}
