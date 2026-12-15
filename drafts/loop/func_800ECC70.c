/* z-ai/glm-5.3-flash, round 5 of 7: 26 word(s) differ */
#include "common.h"

extern int **D_800BCE60;
extern char *D_80112DFC;
extern void func_800EC824(void *);
extern void func_800EC880(int);
extern int func_800ECBEC(int);

int func_800ECC70(int a0, int *a1)
{
    char *p;
    int ret;

    p = D_80112DFC + (*D_800BCE60)[1] * 160 + 12;
    *(int *)(D_80112DFC + 0x14C) = (int)p;
    func_800EC824(p);
    func_800EC880(a0);
    ret = func_800ECBEC(a0);
    *(int *)(D_80112DFC + 0x1B8) += 1;
    *a1 = *(short *)(D_80112DFC + 0xA);
    *(int *)(D_80112DFC + 0xCDC8) += 1;
    return ret;
}
