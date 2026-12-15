/* z-ai/glm-5.3-flash, round 3 of 6: 39 word(s) differ */
#include "common.h"

extern unsigned char *D_80112DF8;
extern int *D_80112DC0;

extern void func_800E267C(int arg);
extern int func_800E6A6C(int a, short b);

void func_800E9E20(void)
{
    unsigned char *p;
    int r;

    p = D_80112DF8;
    func_800E267C(p[4]);
    p = D_80112DF8;
    r = func_800E6A6C(p[0xA], *(short *)(p + 0x1A));
    if (r == 4) {
        p = D_80112DF8;
        p[1] = p[1] + 1;
        p = *(unsigned char **)((char *)*D_80112DC0 + 0x5C);
        r = 0x3B;
    } else {
        p = D_80112DF8;
        r = p[1] + 3;
    }
    p[1] = r;
}
