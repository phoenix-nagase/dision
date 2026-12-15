/* claude-sonnet-5-5, round 1 of 4: 4 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DDA58 *D_800DDA58;

void func_800D7C88(s32 arg)
{
    if ((short)arg == -1) {
        D_800DDA58->f40 = 0;
        D_800DDA58->f41 = 0;
    } else {
        D_800DDA58->f40 = 1;
        D_800DDA58->f41 = arg;
    }
}
