/* z-ai/glm-5.3-flash, round 3 of 6: 46 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBB4;

void func_8002B610(int *a0, int a1, int a2)
{
    int t;
    int d;
    int n;
    int *s;

    t = a2;
    d = t != 0 ? 0x918 : 0x800;
    a2 = a1 / d;
    n = 8;
    s = D_800BCBB4;
    s[0] = n;
    s[4] = (int)a0;
    s[2] = t;
    s[6] = 0;
    s[10] = 0;
    s[13] = 0;
    s[14] = 0;
    s[3] = a2;
    s[5] = (int)a0 + n * a2 * 4;
    s[7] = (int)a0;
    s[1] = (d - 0x20) >> 2;
    s[8] = s[5];
    s[9] = -1;
    s[11] = s[7];
    s[12] = s[8];
    s[15] = s[7];
    s[16] = s[8];
}
