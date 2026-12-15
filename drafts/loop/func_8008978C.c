/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 244, built 256 (53 word(s) differ word by word) */
#include "common.h"

extern void *D_800BCF90;
extern int *D_800BCE54;
extern void func_80087520(int, int, int);
extern int *func_8007FDB4(void *, int, int);
extern void func_80088A84(void);
extern void func_80089C40(void);

void func_8008978C(int a0, int a1, int a2)
{
    int *p;

    func_80087520(a0, a1, a2);
    p = func_8007FDB4((char *)D_800BCF90 + 0x36C4, 1, 5);
    if (p != 0) {
        p[0] = 0x5BFFFF;
        p[1] = a0 + 0xC8000;
        p[2] = a1 + 0xB4000;
        p[3] = a2 - 0x190000;
        p[4] = (int)func_80088A84;
    }
    if (*D_800BCE54 & 2) {
        p = func_8007FDB4((char *)D_800BCF90 + 0x36C4, 1, 5);
        if (p != 0) {
            p[0] = 0x12C0001;
            p[1] = a0;
            p[2] = a1;
            p[3] = a2;
            p[4] = (int)func_80089C40;
        }
    }
}
