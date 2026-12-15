/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 188, built 184 (42 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern char D_800BCEC0[];
extern int func_80044034(void);

void func_8004A2D8(int a0)
{
    unsigned char *p = (unsigned char *)D_800BCEC0 + a0 * 184;

    switch (p[0x64]) {
    case 1:
        if (*(short *)(p + 0x80) == 0)
            p[0x64] = 2;
        break;
    case 0:
        if (func_80044034() == 0) {
            p[0x64] = 1;
            *(short *)(p + 0x80) = 0x4000;
        }
        break;
    case 2:
        p[0x63] = 0xFF;
        break;
    default:
        p[0x64] = 0;
        break;
    }
}
