/* z-ai/glm-5.3-flash, round 3 of 6: 4 word(s) differ */
#include "common.h"

extern void func_80087C7C();
extern void func_80087EE0();
extern void func_80087168();
extern int *func_8007FDB4();
extern void func_8008812C();
extern char D_800BCF90[];

void func_800881BC(int a0, int a1, int a2)
{
    int *p;

    func_80087C7C(a0, a1, a2);
    func_80087EE0(a0, a1, a2);
    func_80087168(a0, a1, a2, 0xBB8001E);
    p = func_8007FDB4(D_800BCF90 + 0x36C4, 1, 5);
    if (p != 0) {
        p[0] = 0x18FFFF;
        p[4] = (int)func_8008812C;
    }
}
