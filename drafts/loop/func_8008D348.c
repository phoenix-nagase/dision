/* claude-sonnet-5-5, round 2 of 5: size differs: retail 416, built 212 (103 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_8008CD80();
extern void func_8008CEFC();

void func_8008D348(int *a0)
{
    char *s1 = (char *)a0;
    short *s0 = (short *)(s1 + 0x10);
    int s2 = *(int *)(s1 + 0xC);
    int v1 = *(int *)((char *)D_800BCE60 + 0x28);
    int s3 = 0;

    s0[0x10] = 0x28;
    s0[0x11] = -0xF;
    s0[0x12] = 0;
    *(int *)(s0 + 0x14) = 0x25;
    *(int *)(s0 + 0x16) = (v1 << 9) - v1;
    if (func_8008CD80(s0, s2, s3) == 0)
        return;
    func_8008CEFC(s1, s0, 3, -0x13E);
    s0[0x10] = -s0[0x10];
    *(int *)(s0 + 0x16) = 0x3E8 - *(int *)(s0 + 0x16);
    if (func_8008CD80(s0, s2, s3) == 0)
        return;
    func_8008CEFC(s1, s0, 3, 0x13E);
}
