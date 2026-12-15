/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 18 word(s) differ */
#include "common.h"

extern int D_80194900;
extern int D_80194938;
extern int D_8019493C;
extern int *D_80194940;

int SpuInitMalloc(int size, int *base)
{
    int x;

    if (size <= 0)
        return 0;

    x = D_80194900;
    base[0] = 0x40001010;
    D_80194940 = base;
    D_8019493C = 0;
    D_80194938 = size;
    base[1] = (0x10000 << x) - 0x1010;

    return size;
}
