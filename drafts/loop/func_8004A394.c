/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 224, built 216 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern int func_80044034(void);
extern void *D_800BCEC0;

void func_8004A394(int idx)
{
    unsigned char *p = (unsigned char *)D_800BCEC0 + idx * 184;

    switch (p[0x64]) {
    case 0:
        if (func_80044034() == 0) {
            *(short *)(p + 0x80) = 0x2000;
            p[0x64] = 1;
        }
        break;
    case 1:
        if (*(short *)(p + 0x80) == 0) {
            p[0x64] = 2;
        }
        break;
    case 2:
        if (func_80044034() == 0) {
            p[0x64] = 3;
        }
        break;
    case 3:
        p[0x63] = 0xFF;
        break;
    default:
        p[0x64] = 0;
        break;
    }
}
