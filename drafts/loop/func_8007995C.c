/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 120, built 200 (50 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007995C(int *a0, int a1, VECTOR *a2)
{
    SVECTOR *v = *(SVECTOR **)&a0[2];
    VECTOR *b = *(VECTOR **)&a0[0];

    gte_SetIR1(a1);
    gte_SetIR2(v->vx >> 5);
    gte_SetIR3(v->vy >> 5);
    gte_SetIR0(v->vz >> 5);
    gte_gpf();

    a2->vy = b->vy + gte_GetMAC2();
    a2->vz = b->vz + gte_GetMAC3();
    a2->vx = b->vx + gte_GetMAC1();
}
