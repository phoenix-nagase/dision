/* z-ai/glm-5.3-flash, round 3 of 6: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80031CD8();

void func_8007A060(int **a0, int *a1, int *a2)
{
    VECTOR d;
    int *p;
    int x, y, z;
    int vx, vy, vz;

    p = *a0;
    x = a1[0];
    y = a1[1];
    z = a1[2];
    vx = p[0];
    vy = p[1];
    vz = p[2];
    d.vx = vx - x;
    d.vy = vy - y;
    d.vz = vz - z;
    func_80031CD8(&d, a2 + 4);
    a2[0] = a1[0];
    a2[1] = a1[1];
    a2[2] = a1[2];
}
