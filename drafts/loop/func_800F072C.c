/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 132, built 128 (27 word(s) differ word by word) */
#include "common.h"

extern void *D_80112DB0;
extern void *D_80112DC4;
extern void func_8002C8D8(void *, int, int);

int func_800F072C(void)
{
    unsigned char *p;
    unsigned char *a0;
    unsigned char *q;
    int v;

    p = (unsigned char *)D_80112DB0;
    a0 = p + 0x169C;
    if (*(int *)(p + 0x1698) == 0)
        return 0;

    q = (unsigned char *)D_80112DC4;
    if (*(int *)(q + 0x12C) != 0)
        v = 0x912;
    else
        v = *(unsigned short *)(q + 0x12C);

    *(unsigned short *)a0 = v;
    *(unsigned short *)(a0 + 2) = 0;
    *(unsigned short *)(a0 + 4) = 0;
    *(unsigned short *)(a0 + 6) = 0;
    *(unsigned short *)(a0 + 8) = 0;
    func_8002C8D8(a0, 1, 0);
    return 1;
}
