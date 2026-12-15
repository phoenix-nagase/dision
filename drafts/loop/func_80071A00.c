/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 176, built 180 (40 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
extern void *D_800BD098;
extern void *D_800BCE5C;

void func_80071A00(int arg)
{
    volatile int *p;
    int *q;
    void *r;
    int arr[6];
    int x;

    p = *(volatile int **)&D_800BD098;
    if (p[7] == 0)
        return;
    if (func_800718A0(arg, p[1], 0x96) == 0)
        return;

    q = *(int **)&D_800BD094;
    q[4] |= 0x4000;

    p = *(volatile int **)&D_800BD098;
    p[7] = p[7] - 1;

    r = *(void **)&D_800BCE5C;
    func_8002DB4C(0x1A);
    func_80029448(0xA);
    func_80071770(r, arr);
    x = 0x7010102;
    func_80068800(*(int *)r, arr, (char *)r + 0x38, p[6]);
}
