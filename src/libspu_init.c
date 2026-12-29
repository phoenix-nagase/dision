#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libspu.h"
#include "sdk_internal.h"

void _SpuInit(int arg);

void SpuInit(void) {
    _SpuInit(0);
}
