/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 244, built 236 (48 word(s) differ word by word) */
#include "common.h"

extern int D_800B46C4;
extern int D_800B46C8;
extern int D_800B46D8;
extern int D_800B46DC[];
extern char D_800C7CB8[];
extern char *D_800B472C;

extern void _dirFailAuto();
extern void latchDirectPadCommand();
extern int _padInitSioMode();

void func_8009DF98(int mode)
{
    int i;
    char *p;

    while (1) {
        i = D_800B46C4;
        p = D_800C7CB8 + i * 240;

        if (mode == -9) {
        } else if (mode == 0) {
            D_800B46DC[i] = 0;
        } else {
            _dirFailAuto(p);
            latchDirectPadCommand(p);
        }

        D_800B46C8 = 0;
        *(short *)(D_800B472C + 0xA) = 0;

        i = D_800B46C4 + 1;
        D_800B46C4 = i;

        mode = 0xFFFF;
        if (D_800B46D8 < i || _padInitSioMode(D_800C7CB8 + i * 240) != 0)
            return;
    }
}
