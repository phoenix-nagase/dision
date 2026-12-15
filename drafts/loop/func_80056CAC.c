/* z-ai/glm-5.3-flash, round 5 of 7: 35 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800BD048;
extern int func_80056B88(int);
extern int func_80056B30(int);

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    short s20;
    short s22;
    short s24;
    short s26;
} St;

int func_80056CAC(int a0, int a1, int a2, unsigned a3, unsigned p4, unsigned p5,
                  int p6, int p7, int p8, int p9)
{
    St s;
    int base;
    unsigned t2, t3;

    D_800BD048 = a2;
    base = a2 + 0x11044;
    a3 = (a3 + 3) >> 2 << 2;
    s.fC = base;
    base = base + a3;
    s.f4 = a0;
    s.f8 = a3;
    s.f10 = base;
    t2 = (p4 + 3) >> 2;
    t3 = (p5 + 3) >> 2;
    base = base + t2 * 4;
    s.f14 = base;
    base = base + t2 * 4;
    s.f18 = base;
    base = base + t3 * 4;
    s.f1C = base;
    base = base + t3 * 4;
    s.f0 = a1;
    s.s20 = p6;
    s.s22 = p7;
    s.s24 = p8;
    s.s26 = p9;
    func_80056B88((int)&s);
    func_80056B30((int)&s);
    func_8002C6A8(0, (int)&s);
    return base;
}
