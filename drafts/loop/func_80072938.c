/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 164, built 192 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BD088;
extern void *D_800BD08C;
extern void *D_800BD090;
extern Unk800BD094 *D_800BD094;

void func_80072938(char *arg, int a1)
{
    if (*(int *)((char *)D_800BCE60 + 0x128) >= 0)
    {
        func_80073B18(arg, D_800BD088, D_800BD08C, D_800BD090, 0);
        return;
    }
    if (*(int *)(arg + 0x120) & 4)
    {
        func_8006DD5C(arg + 0x120, D_800BD088, D_800BD08C, D_800BD090,
                      arg, a1, D_800BD094);
        return;
    }
    func_8006D0DC(arg + 0x120, D_800BD088, D_800BD08C, D_800BD090);
}
