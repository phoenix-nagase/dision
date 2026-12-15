/* claude-sonnet-5-5, round 2 of 5: size differs: retail 212, built 240 (58 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80061ED4(char *a0, char *a1, char *a2, char *a3)
{
    int t0, v1;
    char *t1;
    int idx;
    int flag;

    gte_ldv3(a0, a1, a2);
    t0 = *(int *)(a0 + 8);
    t1 = *(char **)(a3 + 4);
    gte_rtpt();
    v1 = *(int *)(a1 + 8);
    *(int *)(t1 + 4) = t0;
    *(int *)(t1 + 0x10) = v1;
    t0 = *(unsigned short *)(a2 + 6);
    v1 = *(int *)(a2 + 8);
    *(unsigned short *)(t1 + 0x24) = t0;
    *(int *)(t1 + 0x1C) = v1;
    t0 = *(unsigned short *)(a0 + 6);
    v1 = *(unsigned short *)(a1 + 6);
    *(unsigned short *)(t1 + 0xC) = t0;
    *(unsigned short *)(t1 + 0x18) = v1;
    t0 = *(short *)(a3 + 0x26A);
    v1 = *(short *)(a3 + 0x268);
    *(unsigned char *)(t1 + 7) = 0x34;
    *(short *)(t1 + 0xE) = t0;
    *(short *)(t1 + 0x1A) = v1;
    idx = *(int *)(a3 + 0x264);
    gte_stflg(&flag);
    if (flag >= 0) {
        *(char **)(a3 + 4) = *(char **)(a3 + 4) + 0x28;
        *(unsigned int *)t1 = *(unsigned int *)(*(char **)a3 + idx * 4) | 0x09000000;
        *(unsigned int *)(*(char **)a3 + idx * 4) = (unsigned int)t1 & 0xFFFFFF;
        gte_stsxy3(t1 + 8, t1 + 0x14, t1 + 0x20);
    }
}
