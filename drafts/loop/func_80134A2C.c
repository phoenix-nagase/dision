/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 104, built 108 (18 word(s) differ word by word) */
#include "common.h"

extern int *D_80194F08;
extern void (*D_80194ED0)();

int func_80134A2C(void)
{
    int *p;

    p = D_80194F08;
    if ((p[1] & 1) == 0)
        return 0;
    if ((p[0] & 1) == 0)
        return 0;
    if (D_80194ED0 != 0)
        D_80194ED0();
    return 1;
}
