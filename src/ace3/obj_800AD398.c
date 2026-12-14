#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int func_800AD398(u_int *p);   /* DecDCTBufSize */

/* DecDCTBufSize */
int func_800AD398(u_int *p) {
    return *p & 0xFFFF;
}
