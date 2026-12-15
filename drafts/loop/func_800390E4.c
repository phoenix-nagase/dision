/* claude-sonnet-5-5, round 1 of 2: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk800BCE4C **D_800BCE5C;

void *func_800390E4(unsigned *a0)
{
    Unk800BCE4C *p;
    unsigned short *s = (unsigned short *)a0;
    int *w = (int *)a0;

    p = *(Unk800BCE4C **)((char *)D_800BCE5C + ((a0[0] >> 6) & 0xFC));
    p->f0 |= 0x14000;
    *(unsigned short *)((char *)p + 0x18) = s[2];
    *(unsigned short *)((char *)p + 0x1A) = s[3];
    *(unsigned short *)((char *)p + 0x1C) = s[4];
    p->f8.vx = w[3] << 12;
    p->f8.vy = w[4] << 12;
    p->f8.vz = w[5] << 12;
    return (char *)a0 + 0x18;
}
