/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 216, built 248 (60 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { char pad0[4]; void *f4; char pad8[0x10]; int f18; int f1C; } S98;
typedef struct { char pad0[0x10]; int f10; } S94;

extern S98 *D_800BD098;
extern S94 *D_800BD094;
extern void *D_800BCE5C[];

void func_80071DE4(int a0)
{
    S98 *a1;
    S94 *b;
    void *p;
    void *q;
    int idx;

    a1 = D_800BD098;
    if (a1->f1C != 0 && a1->f18 != -1)
    {
        if (func_800718A0(a0, a1->f4, 0xB4) != 0)
        {
            b = D_800BD094;
            b->f10 |= 0x4000;
            a1 = D_800BD098;
            a1->f1C = a1->f1C - 1;
            p = D_800BCE5C[0];
            func_8002DB4C(0x19);
            func_80029448(7);
            a1 = D_800BD098;
            func_80068F34(*(void **)p, (char *)p + 8, (char *)p + 0x38, a1->f18);
            a1 = D_800BD098;
            idx = a1->f18 & 0x3F;
            q = D_800BCE5C[idx];
            func_8008350C((char *)q + 8, (char *)q + 0x38);
        }
    }
}
