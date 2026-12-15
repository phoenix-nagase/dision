/* claude-opus-5-5, round 1 of 2: size differs: retail 20, built 32 (3 word(s) differ word by word) */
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

extern unsigned char D_800CA350[0x100];   /* gpu_ctlbuf */

int func_800A9E3C(int i)
{
    return D_800CA350[i];
}
