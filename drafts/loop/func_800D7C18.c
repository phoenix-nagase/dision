/* z-ai/glm-5.3-flash, round 3 of 6: 1 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DDA50 *D_800DDA50;

POLY_FT4 *func_800D7C18(void)
{
    Unk800DDA50 *q;
    POLY_FT4 *p;
    int i;

    i = *(int *)((char *)D_800BCE60 + 4);
    q = D_800DDA50;
    p = ((POLY_FT4 **)q)[i];
    q->f8 = p;
    return p;
}
