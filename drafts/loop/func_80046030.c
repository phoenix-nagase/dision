/* z-ai/glm-5.3-flash, round 1 of 4: 46 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern char D_800C6D80[];
extern int D_800C6FD0[];
extern void func_8004651C(int);
extern void func_800464B0(int);

void func_80046030(void)
{
    unsigned char *p;
    int *q;
    int i;
    int c;

    p = (unsigned char *)D_800C6D80 + 8;
    q = &D_800C6FD0[2];
    for (i = 2; i < 0x40; i++) {
        if (*p == 0) {
            if (*q & 1) {
                *p = 0xFF;
            }
        } else if (*q & 1) {
            func_8004651C(2);
        }
        p += 4;
        q++;
    }

    p = (unsigned char *)D_800C6D80;
    c = p[1];
    if (c != 0xFF) {
        if (c == p[2]) {
            func_800464B0(p[2]);
        }
        if (c == p[3]) {
            func_800464B0(p[3]);
        }
    }
}
