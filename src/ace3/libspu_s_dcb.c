#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void _SpuDataCallback(DmaHandler);

void _SpuDataCallback(DmaHandler value) {
    DMACallback(4, value);
}
