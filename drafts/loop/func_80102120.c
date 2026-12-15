/* claude-sonnet-5-5, round 3 of 6: 4 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

void func_80102120(MATRIX *m)
{
    m->m[0][0] >>= 1;
    m->m[0][1] >>= 1;
    m->m[0][2] >>= 1;
    m->m[2][1] >>= 1;
    m->m[2][0] >>= 1;
    m->m[2][2] >>= 1;
}
