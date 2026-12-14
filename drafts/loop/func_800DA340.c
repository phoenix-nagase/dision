/* z-ai/glm-5.3-flash, round 5 of 7: 40 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern short *func_800DA2A8(int);

int func_800DA340(void)
{
    int sum0 = 0;
    int sum1 = 0;
    int i = 0;
    short *p0 = func_800DA2A8(0);
    short *p1 = func_800DA2A8(1);

    for (; i < 100; i++)
    {
        int a = *p0++;
        int b = *p1++;
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        sum0 += a;
        sum1 += b;
    }
    sum0 /= 100;
    sum1 /= 100;
    return (sum0 + sum1) / 2;
}
