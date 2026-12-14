/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 232, built 220 (47 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern void func_800AC7F8(char *prim, unsigned char a, unsigned char b, int flags, int z);

char *func_800D8F3C(unsigned char *src, char *buf, u32 *ot)
{
    unsigned char b0, b1, b2, b3;
    unsigned short h4, h6;
    char *next;
    char *p;
    short t;
    int flags;

    b0 = src[0];
    b1 = src[1];
    b2 = src[2];
    b3 = src[3];
    h6 = *(unsigned short *)(src + 6);
    h4 = *(unsigned short *)(src + 4);
    next = buf + 0xC;
    p = buf;
    flags = ((b2 & 3) << 7) | ((b3 & 3) << 5);
    t = ((h6 & 0x100) << 16) >> 20;
    flags |= t;
    flags |= (h4 & 0x3FF) >> 6;
    t = h6 & 0x200;
    func_800AC7F8(p, b0, b1, flags | (t << 2), 0);
    *(u32 *)p = (*ot & 0xFFFFFF) | (*(u32 *)p & 0xFF000000);
    *ot = ((u32)p & 0xFFFFFF) | (*ot & 0xFF000000);
    return next;
}
