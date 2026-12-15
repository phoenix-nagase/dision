/* claude-sonnet-5-5, round 1 of 2: size differs: retail 60, built 64 (9 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int func_800A2DE8(void) {
    if (CD_init() == 0) {
        return CD_initvol() == 0;
    }
    return 0;
}
