/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 220, built 244 (56 word(s) differ word by word) */
#include "common.h"

extern int func_80084318(void *, int, int, int);

int *func_800846CC(void *a0, void *a1, int *a2, int a3)
{
    int *buf = a1;
    int *p;

    if (*(short *)((char *)a2 + 4) <= 0)
        return buf;
    if (*(short *)((char *)a2 + 6) <= 0)
        return buf;

    p = (int *)((char *)buf + 0x10);
    *(int *)buf = ((u32)p & 0xFFFFFF) | 0x3000000;
    *(int *)((char *)buf + 4) = 0xE1000218;
    *(int *)((char *)buf + 8) = 0xE20C6318;
    *(int *)((char *)buf + 0xC) = 0;
    /* mtc2 0x64838383 -> $6, mtc2 a3 -> $8 (handwritten) */
    p = (int *)func_80084318(p, 0x4696, *(int *)((char *)a2 + 0), *(int *)((char *)a2 + 4));
    *(int *)((char *)p + 4) = 0xE1000220;
    *(int *)p = 0x3000000;
    *(int *)((char *)p + 8) = 0xE2000000;
    *(int *)((char *)p + 0xC) = 0;
    *(u32 *)p = (*(u32 *)p & 0xFFFF) | (*(u32 *)a0 & 0xFFFF0000);
    *(u32 *)a0 = (*(u32 *)a0 & 0xFFFF) | (((u32)buf << 8) & 0xFFFF0000);
    return (int *)((char *)p + 0x10);
}
