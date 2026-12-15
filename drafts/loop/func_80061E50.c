/* z-ai/glm-5.3-flash, round 1 of 4: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    u32 f8;
} AvgS;

void func_80061E50(AvgS *dst, AvgS *a, AvgS *b)
{
    dst->f0 = (a->f0 + b->f0) >> 1;
    dst->f2 = (a->f2 + b->f2) >> 1;
    dst->f4 = (a->f4 + b->f4) >> 1;
    dst->f8 = ((a->f8 & 0xFEFEFEFF) + (b->f8 & 0xFEFEFEFF)) >> 1;
    dst->f6 = ((a->f6 & 0xFEFEFEFF) + (b->f6 & 0xFEFEFEFF)) >> 1;
}
