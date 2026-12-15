/* z-ai/glm-5.3-flash, round 1 of 4: 24 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern unsigned char D_800BCEC0[];
extern unsigned char D_800BCE5C[];

void func_8004A018(int idx)
{
    unsigned char *p;
    char *o;

    p = &D_800BCEC0[idx * 184];
    o = ((char **)D_800BCE5C)[idx];

    switch (p[0x64])
    {
    case 0:
        p[0x64] = 1;
        *(int *)(o + 0x38) = 0;
        *(int *)(o + 0x3C) = 0;
        *(int *)(o + 0x40) = 0;
        *(int *)(o + 0x20) = 0;
        *(int *)(o + 0x24) = 0;
        *(int *)(o + 0x28) = 0;
        *(short *)(p + 0x80) = 0;
        *(short *)(p + 0x82) = 0;
        *(short *)(p + 0x84) = 0;
        break;
    case 1:
        break;
    case 2:
        p[0x64] = 0;
        break;
    default:
        p[0x63] = 0xFF;
        break;
    }
}
