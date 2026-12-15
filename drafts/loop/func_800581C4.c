/* claude-sonnet-5-5, round 1 of 4: size differs: retail 308, built 328 (74 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD044;
extern int *D_800BCD8C;
extern void func_80058134(void);

int func_800581C4(void)
{
    int n;
    int *p;
    char *g;

    n = *(int *)((char *)D_800BCE60 + 4);
    p = D_800BD044;
    p[8] = (int)((char *)p + n * 8 + 0xC);
    p[7] = p[n + 1];
    ClearOTagR((u_long *)p[8], 2);
    if (func_80057720()) {
        func_80058134();
        g = (char *)D_800BCE60;
        if ((~*(int *)(g + 0x96C) & 0x10) == 0)
            goto dflt;
        switch (*(unsigned char *)(g + 0x3A8)) {
        case 9:
        case 21:
        case 23:
        case 25:
        case 28:
            return 0x60000007;
        default:
        dflt:
            return *(int *)((char *)D_800BCE60 + 0x3A0) | 0x60000000;
        }
    }
    if (D_800BCD8C[1] != 0) {
        D_800BD044[7] = (int)func_8002D3F4((u_long *)D_800BD044[8], (u_long *)D_800BD044[7]);
    }
    DrawOTag((u_long *)(D_800BD044[8] + 4));
    return 0;
}
