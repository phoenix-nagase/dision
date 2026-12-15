/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 164, built 184 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD098;
extern int *D_800BD094;
extern int *D_800BCE5C;

void func_80071F60(int a0)
{
    int *p;
    int *q;
    int *r;
    int *s0;
    int buf[7];

    p = D_800BD098;
    if (p[7] == 0)
        return;
    if (func_800718A0(a0, p[1], 0xB4) == 0)
        return;
    q = D_800BD094;
    q[4] |= 0x4000;
    p = D_800BD098;
    p[7] = p[7] - 1;
    r = D_800BCE5C;
    s0 = (int *)*r;
    func_8002DB4C(0x10);
    func_80029448(9);
    func_80071770((int)s0, buf);
    func_800689E8(s0[0], buf, (int)(s0 + 0xE), p[6]);
}
