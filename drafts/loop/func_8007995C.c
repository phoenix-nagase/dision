/* claude-sonnet-5-5, round 4 of 7: size differs: retail 120, built 124 (28 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007995C(Unk8007A260_A *a0, s32 a1, s32 *a2)
{
    s32 *p = a0->f8;
    s32 x = p[0] >> 5;
    s32 y = p[1] >> 5;
    s32 z = p[2] >> 5;
    s32 *b = a0->f0->f0;

    a2[1] = a1 * y + b[1];
    a2[2] = a1 * z + b[2];
    a2[0] = a1 * x + b[0];
}
