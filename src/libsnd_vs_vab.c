#include "common.h"
#include "vab.h"

extern void SpuFree(unsigned int);
#ifdef REGION_INTERNATIONAL
extern int _spu_getInTransfer(void);
#endif

void SsVabClose(short vab)
{
    int v;
#ifdef REGION_INTERNATIONAL
    int state;
#endif

    if ((unsigned short)vab >= VAB_SLOTS)
        return;

    v = (short)vab;
#ifdef REGION_INTERNATIONAL
    state = vabState[v];
    if (state > VAB_PENDING)
        return;
    if (state == VAB_FREE)
#else
    if (vabState[v] != VAB_READY)
#endif
        return;

    SpuFree(vabSpuAddress[v]);
    vabState[v] = VAB_FREE;
    vabCount = vabCount - 1;
#ifdef REGION_INTERNATIONAL
    if (_spu_getInTransfer() == 1)
        _spu_setInTransfer(0);
#endif
}
