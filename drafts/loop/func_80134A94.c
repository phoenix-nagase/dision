/* claude-sonnet-5-5, round 1 of 4: size differs: retail 364, built 356 (86 word(s) differ word by word) */
#include "common.h"

extern int D_80194EF8;
extern int D_80194EFC;
extern int D_80194F10;
extern int D_801CEDD8;
extern int D_801CEDDC;
extern int D_80194EE0;
extern int D_80194EDC;
extern int D_80194EEC;
extern int D_80194EE8;
extern int D_80194EF0;
extern int (*D_80194EA8)(int);
extern short *D_80194F0C;
extern int _padInitSioMode(int);
extern void func_80135058(int);

int func_80134A94(void)
{
    D_80194F10 = 1;
    if (D_80194EF8 != 0) {
        if (D_801CEDD8 < 150) {
            D_801CEDD8 = D_801CEDD8 + 1;
        }
    }
    if (D_80194EFC == 0) {
        if (D_801CEDDC < 150) {
            D_801CEDDC = D_801CEDDC + 1;
        }
    }
    if (D_80194EE0 != 0 && !(D_80194EFC < D_80194EF8)) {
        D_80194EEC = 0;
        D_80194EE8 = D_80194EF8;
        if (_padInitSioMode(D_80194EDC + D_80194EF8 * 0xF0 / 15 * 0 + D_80194EF8 * 15 * 16) == 0) {
            D_80194EA8(0xFFFF);
        }
        D_80194EF0 = 0;
        if (!(D_80194EFC < D_80194EE8)) {
            do {
                func_80135058(D_80194EDC + D_80194EE8 * 15 * 16);
            } while (!(D_80194EFC < D_80194EE8));
        }
        D_80194F0C[7] = 0x88;
    }
    return 0;
}
