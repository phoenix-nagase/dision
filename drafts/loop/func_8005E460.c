/* z-ai/glm-5.3-flash, round 2 of 5: 14 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BCE54;
extern int func_8007EB30(int, int, int, int);

int func_8005E460(int a0, int a1, int a2)
{
    int base;
    int tbl;
    unsigned short *p;
    unsigned short s0;
    int v;

    base = (int)D_800BCE54;
    tbl = *(int *)(base + 0x248);
    p = (unsigned short *)((a1 << 9) + tbl + (a0 << 1));
    s0 = *p;
    v = s0 & 0xFE00;
    if (a2) {
        *p = a2 | v;
        if (*(volatile int *)base & 2) {
            func_8007EB30(a0, a1, a2, s0 & 0x1FF);
        }
    }
    return s0 & 0x1FF;
}
