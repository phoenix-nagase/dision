/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 196, built 192 (48 word(s) differ word by word) */
#include "common.h"

extern int D_800BCE60;
extern int D_80112DC4;
extern int D_80112DF8;

int func_800E69A8(int x)
{
    int *p;

    switch (x)
    {
    case 0:
        return 0x12;
    case 1:
        return 0x11;
    case 2:
        p = (int *)D_800BCE60;
        p[0x259] &= -2;
        ((int *)D_80112DC4)[0x25] = 0x60000004;
        ((char *)D_80112DF8)[2] = 1;
        return 0;
    case 3:
        p = (int *)D_800BCE60;
        *(short *)((char *)p + 0x954) = x;
        p[0x25B] |= 0x10;
        ((char *)D_80112DF8)[2] = 1;
        return 0x12;
    }
    return 0;
}
