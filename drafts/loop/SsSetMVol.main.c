/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

typedef struct {
    unsigned int mask;
    short mvol;
    short rvol;
    char pad[0x20];
} SpuCommonAttr;

extern void SpuSetCommonAttr(SpuCommonAttr *attr);

void SsSetMVol(short mvol, short rvol)
{
    SpuCommonAttr attr;

    attr.mask = 3;
    attr.mvol = mvol * 129;
    attr.rvol = rvol * 129;
    SpuSetCommonAttr(&attr);
}
