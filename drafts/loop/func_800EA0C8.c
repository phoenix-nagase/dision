/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 252, built 248 (25 word(s) differ word by word) */
#include "common.h"

extern char *D_80112DC4;
extern char *D_80112DF8;
extern void func_800E6A6C(unsigned char, short);
extern int func_800E5A28(unsigned char, unsigned char, int, int);

void func_800EA0C8(void)
{
    char *p;
    int r;

    if (*(u32 *)(D_80112DC4 + 0xE0) < 2u) {
        char **pp = &D_80112DF8;

        func_800E6A6C((unsigned char)(*pp)[0xA], *(short *)(*pp + 0x1A));
        p = *pp;
    } else {
        p = D_80112DF8;
    }

    r = func_800E5A28((unsigned char)p[4], (unsigned char)p[5], -1, 1);
    if (r == -1) {
        D_80112DF8[1] = D_80112DF8[1] + 1;
    }
    if (r == 1) {
        if ((*(u32 *)(D_80112DC4 + 0xE0) - 2) < 3u) {
            D_80112DF8[0] = 0x10;
        } else {
            D_80112DF8[0] = 0xD;
        }
        D_80112DF8[1] = 0;
    }
}
