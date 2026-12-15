/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 184, built 188 (47 word(s) differ word by word) */
#include "common.h"

extern int *D_800BCE54;
extern void func_800829BC();
extern void func_80081C30();
extern int *func_8007ED9C();
extern void func_80081FDC();

void func_800821EC(int a0, int a1, int a2)
{
    int *p;
    int t;

    if (*D_800BCE54 & 0x100) {
        func_800829BC(a0, a1, 9);
        func_80081C30(a0, a1, 0, 1);
        return;
    }
    if (a2 & 1)
        return;
    p = func_8007ED9C(4, a0, a1);
    t = (*p & 0xFFFF01FF) | ((a2 & 0x7F) << 9);
    *p = t;
    func_80081FDC(a0, a1, a2, t);
}
