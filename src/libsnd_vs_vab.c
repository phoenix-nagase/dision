#include "common.h"
#include "vab.h"

unsigned char vabState[VAB_SLOTS] __attribute__((section(".bss"))) = {0}; /* FAKE(section): cleared SDK storage. */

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
