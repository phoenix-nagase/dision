/* z-ai/glm-5.3-flash, round 2 of 5: 12 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_800100CC[];

int func_800274E0(unsigned int size)
{
    unsigned int req = (size >> 2) * 4;
    Unk800BCE60 *p = D_800BCE60;

    if ((unsigned)(p->f1C + req) < *(unsigned *)((char *)p + 0x18)) {
        printf(D_800100CC, *(int *)((char *)p + 0x18) - (int)(p->f1C + req), req);
        return 0;
    }
    return *(int *)((char *)p + 0x1C);
}
