/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 216, built 232 (40 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD050;
extern char *D_800BCDA0;
extern void func_8005B5BC(void);

int func_8005B4E4(void)
{
    int n;
    u_long *ot;

    n = *(int *)((char *)D_800BCE60 + 4);
    ot = (u_long *)((char *)D_800BD050 + n * 20 + 12);
    *(u_long **)((char *)D_800BD050 + 0x38) = ot;
    *(u_long **)((char *)D_800BD050 + n * 4 + 4) = *(u_long **)((char *)D_800BD050 + n * 4 + 4);
    *(u_long **)((char *)D_800BD050 + 0x34) = *(u_long **)((char *)D_800BD050 + n * 4 + 4);
    ClearOTagR(ot, 5);
    if (func_800582F8() != 0) {
        func_8005B5BC();
        return 0x60000000 | *(int *)((char *)D_800BCE60 + 0x3A0);
    }
    if (*(int *)((char *)D_800BCDA0 + 4) != 0) {
        *(u_long **)((char *)D_800BD050 + 0x34) = func_8002D3F4(
            *(u_long **)((char *)D_800BD050 + 0x38),
            *(u_long **)((char *)D_800BD050 + 0x34));
    }
    DrawOTag(*(u_long **)((char *)D_800BD050 + 0x38) + 1);
    return 0;
}
