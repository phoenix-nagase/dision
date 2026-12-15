/* claude-opus-5-5, round 1 of 2: size differs: retail 28, built 32 (1 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

u_long func_800A9598(int x, int y)
{
    return 0xe5000000 | ((y & 0x7ff) << 11) | (x & 0x7ff);
}
