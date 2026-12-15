/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 164, built 168 (34 word(s) differ word by word) */
#include "common.h"

extern void func_80089E48(int);
extern int *func_8007EEAC(int, int, int);
extern void func_800807A4(int, int, int, int);

void func_800809F0(int a0, int a1, int a2, u8 a3)
{
    int *p;
    int w;

    func_80089E48(a2);
    p = func_8007EEAC(0, a0, a1);
    *((u8 *)p + 2) = a3;
    w = p[4];
    w = (w & -0x1000) | (a2 & 0xFFF);
    w = w & 0xFF000FFF;
    w = w | (((a2 >> 16) & 0xFFF) << 12);
    p[4] = w;
    func_800807A4(a0, a1, (int)p, w);
}
