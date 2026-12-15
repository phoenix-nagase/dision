/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 120, built 124 (28 word(s) differ word by word) */
#include "common.h"

extern char *D_80112DB8;
extern char D_80112DC4[];
extern char D_80109E28[];
extern void func_800ED000();

void func_800D0970(int arg)
{
    char *base;
    int b;
    char *q;
    int c;
    int idx;
    int t;

    base = D_80112DB8;
    b = *(unsigned char *)(base + 2 + arg * 4);
    q = base + arg + b * 4;
    c = *(unsigned char *)(q + 4);
    idx = *(unsigned char *)(D_80109E28 + c * 8 + 5);
    t = *(int *)(D_80112DC4 + 0x1DC);
    func_800ED000(*(int *)(t + idx * 4), 0x3C0, 0x100, 0x300, 1);
}
