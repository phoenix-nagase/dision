/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 13 word(s) differ */
#include "common.h"

extern int SpuMalloc();
extern void _spu_setInTransfer();
extern char D_801CEBF8[];
extern unsigned short D_801CEC50;

int func_8013134C(int a0, int a1, int a2)
{
    int ret;

    ret = SpuMalloc(a0, a1, a2);
    if (ret == -1) {
        D_801CEBF8[(short)a2] = 0;
        _spu_setInTransfer(0);
        D_801CEC50 = D_801CEC50 - 1;
        return -1;
    }
    return ret;
}
