#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void SsUtReverbOff(void);   /* SpuInit */
void _SpuInit(int arg);

/* SpuInit */
/* no symbol: nothing refers to these bytes */

void SsUtReverbOff(void) {
    _SpuInit(0);
}
