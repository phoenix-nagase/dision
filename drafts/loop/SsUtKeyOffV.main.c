/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 116, built 104 (25 word(s) differ word by word) */
#include "common.h"

extern int D_801CDB3C;
extern short D_801CEBF0;
extern void _SsVmKeyOffNow(int);

int SsUtKeyOffV(int key)
{
    if (D_801CDB3C == 1) {
        return -1;
    }

    D_801CDB3C = 1;

    if ((unsigned short)key < 0x18) {
        D_801CEBF0 = key;
        _SsVmKeyOffNow(0);
        D_801CDB3C = 0;
        return 0;
    }

    D_801CDB3C = 0;
    return -1;
}
