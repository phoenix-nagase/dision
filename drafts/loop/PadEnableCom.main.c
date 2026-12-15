/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 280, built 260 (63 word(s) differ word by word) */
#include "common.h"

extern int D_80194EFC;
extern int D_80194EF8;
extern int D_80194EE0;
extern int D_80194EDC;
extern void (*D_80194EAC)();
extern int D_801CEDD8;
extern int D_801CEDDC;

int PadEnableCom(int mode)
{
    int old;
    int v;

    old = (D_80194EFC << 1) | (D_80194EF8 == 0);
    if (old == mode)
        return old;

    D_80194EE0 = 0;

    if (mode & 1) {
        v = D_801CEDD8;
        D_80194EF8 = 0;
        if (v >= 0x96)
            D_80194EAC(D_80194EDC);
        D_801CEDD8 = 0;
    } else {
        D_80194EF8 = 1;
    }

    if (mode & 2) {
        v = D_801CEDDC;
        D_80194EFC = 1;
        if (v >= 0x96)
            D_80194EAC(D_80194EDC + 0xF0);
        D_801CEDDC = 0;
    } else {
        D_80194EFC = 0;
    }

    D_80194EE0 = 1;
    return old;
}
