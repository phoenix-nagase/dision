#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

int DecDCTBufSize(u_int *p) {
    return *p & 0xFFFF;
}
