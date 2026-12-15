/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 12 word(s) differ */
#include "common.h"

extern int D_80194938;
extern int *D_80194940;
extern void _spu_gcSPU(void);

void SpuFree(int addr)
{
    int i;
    int n;
    int *p;

    n = D_80194938;
    i = 0;
    if (n <= 0)
        goto out;
    p = D_80194940;
    for (; i < n; i++, p += 2) {
        if (p[0] & 0x40000000)
            break;
        if (p[0] == addr) {
            p[0] = addr | 0x80000000;
            break;
        }
    }
out:
    _spu_gcSPU();
}
