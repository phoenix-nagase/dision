/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 200, built 192 (44 word(s) differ word by word) */
#include "common.h"

extern int D_80194EEC;
extern int (*D_80194F2C[])();
extern void (*D_80194EA8)(int);
extern void setRC2wait();
extern int _padClrIntSio0();

void func_80135058(void)
{
    int r;

    r = D_80194F2C[D_80194EEC++]();
    if (r < 0) {
        D_80194EA8(r);
        return;
    }
    if (D_80194EEC != 0) {
        setRC2wait(0x3C);
        if (_padClrIntSio0() == 0) {
            D_80194EA8(-3);
        }
    }
    if (D_80194EEC >= 5) {
        D_80194EEC--;
    }
}
