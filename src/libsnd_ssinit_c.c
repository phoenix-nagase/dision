#include "common.h"

#include "psyq/libetc.h"
extern void func_801318F8(void);
extern long SpuClearReverbWorkArea(long);
extern void _SsInit(void);

void SsInit(void)
{
    ResetCallback();
    func_801318F8();
    SpuClearReverbWorkArea(7);
    _SsInit();
}
