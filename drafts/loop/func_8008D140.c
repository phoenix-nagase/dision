/* claude-sonnet-5-5, round 1 of 2: size differs: retail 260, built 136 (65 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_8008CD80();
extern void func_8008CEFC();

int func_8008D140(char *a0)
{
    int v1 = *(int *)((char *)D_800BCE60 + 0x28);
    char *s0 = a0 + 0x10;

    *(short *)(s0 + 0x22) = -1;
    *(short *)(s0 + 0x24) = 4;
    *(short *)(s0 + 0x20) = 0;
    *(int *)(s0 + 0x28) = 0x28;
    *(int *)(s0 + 0x2C) = v1 * 0x201;
    if (func_8008CD80(s0, *(int *)(a0 + 0xC), 0)) {
        func_8008CEFC(a0, s0, 3, 0x155);
    }
    return 0;
}
