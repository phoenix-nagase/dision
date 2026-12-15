/* z-ai/glm-5.3-flash, round 1 of 4: 26 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BD054;
extern int func_800586AC();

int func_8005860C(int a0, int a1, int a2, int a3, short p5, short p6,
                  short p7, short p8, short p9, short p10, short p11, short p12)
{
    struct {
        int f0;
        int f1;
        int f2;
        int f3;
        short s[8];
    } local;
    int s0;

    D_800BD054 = a2;
    s0 = a2 + 0xD8;
    local.f3 = s0;
    local.f2 = ((unsigned)(a3 + 3) >> 2) << 2;
    s0 += local.f2;
    local.f1 = a0;
    local.f0 = a1;
    local.s[0] = p5;
    local.s[1] = p6;
    local.s[2] = p7;
    local.s[3] = p8;
    local.s[4] = p9;
    local.s[5] = p10;
    local.s[6] = p11;
    local.s[7] = p12;
    func_8002C6A8(0, func_800586AC(&local));
    return s0;
}
