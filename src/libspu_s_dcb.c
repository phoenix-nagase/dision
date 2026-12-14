#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void DMACallback(int a, int b);
void _SpuDataCallback(int);

void _SpuDataCallback(int value) {
    DMACallback(4, value);
}
