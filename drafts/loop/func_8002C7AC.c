/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 128, built 132 (33 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800BCBBC[];
extern int func_8002C5E0();

void func_8002C7AC(int a0, int a1, int a2, int a3)
{
    int idx;
    char *q;
    char *p;

    p = D_800BCBBC;
    *(int *)(p + 0x17C) = a1;
    idx = *(int *)(p + 4);
    *(int *)(p + 4) = idx + 1;
    idx &= 0xF;
    q = p + idx * 20 + 8;
    q[0] = 2;
    *(short *)(q + 2) = a0;
    *(int *)(q + 4) = a1;
    *(int *)(q + 0x10) = a2;
    q[1] = 0;
    *(int *)(D_800BCBBC + 0x180) = a1 + ((func_8002C5E0(a0, idx, a2, a3) >> 2) << 2);
}
