#include "common.h"
#include "vab.h"

extern void SpuFree(unsigned int);

void SsVabClose(short vab)
{
    int v;

    if ((unsigned short)vab >= VAB_SLOTS)
        return;

    v = (short)vab;
    if (vabState[v] != VAB_READY)
        return;

    SpuFree(vabSpuAddress[v]);
    vabState[v] = VAB_FREE;
    vabCount = vabCount - 1;
}
