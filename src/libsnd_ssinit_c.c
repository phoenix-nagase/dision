#include "common.h"

#include "psyq/libetc.h"
#include "psyq/libspu.h"

extern void _SsInit(void);

void SsInit(void)
{
    ResetCallback();
    SpuInit();
    SpuClearReverbWorkArea(7);
    _SsInit();
}
