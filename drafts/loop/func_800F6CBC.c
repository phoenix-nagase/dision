/* z-ai/glm-5.3-flash, round 3 of 6: 48 word(s) differ */
#include "common.h"

extern int func_800AC7F8();

int func_800F6CBC(unsigned char *src, unsigned long *ot, unsigned long *prim)
{
    volatile int flag;
    unsigned long *p, *next, v;
    int flags;

    p = ot;
    next = ot + 3;
    flag = 0;
    flags = ((src[2] & 3) << 7) | ((src[3] & 3) << 5);
    flags |= ((*(unsigned short *)(src + 6) & 0x100) << 16 >> 20) << 16 >> 16;
    flags |= (*(unsigned short *)(src + 4) & 0x3FF) >> 6;
    flags |= ((*(unsigned short *)(src + 6) & 0x200) << 16 >> 16) << 2;
    func_800AC7F8(p, src[0], src[1], flags);
    v = *p;
    *p = (v & 0xFF000000) | (*prim & 0xFFFFFF);
    *prim = (*prim & 0xFF000000) | (v & 0xFFFFFF);
    return (int)next;
}
