/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 212, built 208 (40 word(s) differ word by word) */
#include "common.h"

extern int *D_800BCE60;
extern int *D_800BCE50;
extern int *D_80112DC4;
extern char *D_80112DDC;

void func_800DDFA4(void)
{
    int *p;
    int *s0;
    int t;

    func_800DECA8(2, 0x16);
    func_800DEDF0(2, 0x400000);
    if (D_800BCE60[0x11] == 1)
        return;
    t = D_800BCE50[0x18];
    p = D_80112DC4;
    p[0xA] = t;
    s0 = (int *)func_80027338(t);
    func_800ECDA8(s0[2]);
    func_80027538(s0[2]);
    p = D_80112DC4;
    p[0x75] = func_80027338(s0[0]);
    p[0x77] = func_80027338(s0[1]);
    *(unsigned char *)(D_80112DDC + 1) = *(unsigned char *)(D_80112DDC + 1) + 1;
}
