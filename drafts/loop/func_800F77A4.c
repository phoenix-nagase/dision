/* z-ai/glm-5.3-flash, round 2 of 5: 26 word(s) differ */
#include "common.h"

extern short *func_800F770C(int);
extern int abs(int);

int func_800F77A4(void)
{
    short *p1;
    short *p2;
    int sum1;
    int sum2;
    int i;

    sum1 = 0;
    sum2 = 0;
    p1 = func_800F770C(0);
    p2 = func_800F770C(1);
    i = 0;
    do {
        sum1 += abs(*p1++);
        sum2 += abs(*p2++);
    } while (++i < 100);
    return (short)((sum1 / 100 + sum2 / 100) / 2);
}
