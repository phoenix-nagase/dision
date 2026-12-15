/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 84, built 92 (13 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80035740(s32 arg0, s32 arg1);
extern void *D_800BCE54;
extern void *D_800BCE5C;

void func_800795C8(void *arg0)
{
    s32 n;
    s32 a;

    if (arg0 != 0)
    {
        n = 0x100;
        a = 0;
    }
    else
    {
        n = 0x80;
        a = 1;
    }

    func_80035740(a, n);
    func_800793C4(*(Unk800BCE54_28 **)((char *)D_800BCE54 + 0x28), n,
                  *(Unk800BCE4C **)D_800BCE5C);
}
