/* z-ai/glm-5.3-flash, round 5 of 7: 3 word(s) differ */
#include "common.h"

extern void *D_80112DDC;
extern void *D_80112DC4;
extern void *D_800BCE60;
extern void func_800DEDF0(int, int);

void func_800DCB5C(void)
{
    int p, q, v;

    *(unsigned char *)((int)*(int *)&D_80112DDC + 1) += 1;
    p = *(int *)&D_80112DC4;
    *(short *)(*(int *)(p + 0x16C) + 0xBE) = 1;
    q = *(int *)&D_800BCE60;
    *(short *)(p + 0x84) = 6;
    *(short *)(p + 0x86) = 0;
    v = 3;
    if (!(*(int *)(q + 0x96C) & 0x10))
        v = 1;
    *(int *)(p + 0xE0) = v;
    func_800DEDF0(0, 0x8000);
}
