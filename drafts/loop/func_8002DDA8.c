/* claude-opus-5-5, round 2 of 2: 8 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

/* The in-scope prototype says void, but the target returns a value in $v0.
   Redirect the name so the int-returning definition compiles. */
#define func_8002DDA8 func_8002DDA8_ret
int func_8002DDA8(s32 arg0)
{
    if ((u32)arg0 >= 0x18) {
        return 0xFF;
    }
    D_800C5830[arg0].pad[1] = 2;
    return arg0;
}
