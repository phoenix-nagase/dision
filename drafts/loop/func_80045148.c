/* z-ai/glm-5.3-flash, round 4 of 7: 15 word(s) differ */
#include "common.h"

extern int func_80030D54(int, int);

int func_80045148(int *a)
{
    int t = a[1];
    int x;
    int y = a[0];

    if (t < 0) t = -t;
    x = t;
    if (y < 0) y = -y;
    if (x < y) x = y;

    t = func_80030D54(x, a[2]);
    if (t < 0) t = -t;
    return t;
}
