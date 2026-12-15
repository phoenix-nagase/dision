/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 184, built 196 (45 word(s) differ word by word) */
#include "common.h"

extern s8 D_801CEBD4;
extern u32 D_801946B8;
extern s16 D_801CE3F0[];
extern s16 D_801CEBF0;
extern void _SsVmKeyOffNow(int);

void _SsVmSeqKeyOff(s16 key)
{
    u8 i;

    for (i = 0; i < D_801CEBD4; i++) {
        if (!(D_801946B8 & (1 << i))) {
            if (D_801CE3F0[i * 27] == key) {
                D_801CEBF0 = i;
                _SsVmKeyOffNow(0);
            }
        }
    }
}
