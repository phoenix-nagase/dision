/* z-ai/glm-5.3-flash, round 2 of 5: 1 word(s) differ */
#include "common.h"

extern char D_800C6D80[];
extern void func_800464B0();

int func_8004651C(int a0)
{
    unsigned char *base = (unsigned char *)D_800C6D80;
    unsigned char *p = base + a0 * 4;
    int v1;

    v1 = p[2];
    p[0] = 0;
    p[2] = 0xFF;
    if (v1 != 0xFF) {
        base[v1 * 4 + 1] = 0xFF;
    }

    v1 = p[3];
    p[3] = 0xFF;
    if (v1 != 0xFF) {
        base[v1 * 4 + 1] = 0xFF;
    }

    func_800464B0(a0, p, 0xFF, base);
    return 0xFF;
}
