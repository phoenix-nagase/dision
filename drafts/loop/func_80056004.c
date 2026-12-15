/* z-ai/glm-5.3-flash, round 3 of 6: 16 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCE5C;

int func_80056004(u8 *p)
{
    int b0;
    int b1;
    void *entry;
    short v;
    u8 *r;

    b0 = *p++;
    b1 = *p++;
    entry = ((void **)D_800BCE5C)[b0];
    r = p + *p;
    v = *(short *)((char *)entry + 0x4E);
    p++;
    if (v < b1)
        func_80054EBC(p + *p);
    else
        func_80054EBC(p + 1);
    return (int)r;
}
