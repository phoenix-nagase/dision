/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 244, built 236 (48 word(s) differ word by word) */
#include "common.h"

extern int padCurrentPort;
extern int padSerialStep;
extern int padLastPort;
extern int padPendingSlots[];
extern char D_800C7CB8[];
extern char *padDirectSerialRegs;

extern void _dirFailAuto();
extern void latchDirectPadCommand();
extern int _padInitSioMode();

void func_8009DF98(int mode)
{
    int i;
    char *p;

    while (1) {
        i = padCurrentPort;
        p = D_800C7CB8 + i * 240;

        if (mode == -9) {
        } else if (mode == 0) {
            padPendingSlots[i] = 0;
        } else {
            _dirFailAuto(p);
            latchDirectPadCommand(p);
        }

        padSerialStep = 0;
        *(short *)(padDirectSerialRegs + 0xA) = 0;

        i = padCurrentPort + 1;
        padCurrentPort = i;

        mode = 0xFFFF;
        if (padLastPort < i || _padInitSioMode(D_800C7CB8 + i * 240) != 0)
            return;
    }
}
