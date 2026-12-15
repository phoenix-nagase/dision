/* claude-sonnet-5-5, round 1 of 4: 31 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern short *func_800DA2A8(int);

int func_800DA340(void)
{
    int sum0 = 0;
    int sum1 = 0;
    int i = 0;
    short *p0 = func_800DA2A8(0);
    short *p1 = func_800DA2A8(1);

    do
    {
        int a = *p0++;
        int b = *p1++;
        i++;
        if (a < 0) a = -a;
        sum0 += a;
        if (b < 0) b = -b;
        sum1 += b;
    } while (i < 100);
    sum0 /= 100;
    sum1 /= 100;
    return (short)((sum0 + sum1) / 2);
}
