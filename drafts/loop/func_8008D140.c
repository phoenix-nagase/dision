/* deepseek/deepseek-v4.1-flash-1214, round 5 of 7: size differs: retail 260, built 340 (85 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_8008CD80();
extern void func_8008CEFC();

void func_8008D140(char *a0)
{
    char *s1 = a0;
    char *s0 = s1 + 0x10;
    int v1 = *(int *)((char *)D_800BCE60 + 0x28);
    int *p = (int *)s0;

    p[0] = cfc2(0);
    p[1] = cfc2(1);
    p[2] = cfc2(2);
    p[3] = cfc2(3);
    p[4] = cfc2(4);
    p[5] = cfc2(5);
    p[6] = cfc2(6);
    p[7] = cfc2(7);

    *(short *)(s0 + 0x22) = -1;
    *(short *)(s0 + 0x24) = 4;
    *(short *)(s0 + 0x20) = 0;
    *(int *)(s0 + 0x28) = 0x28;
    *(int *)(s0 + 0x2c) = v1 * 513;

    if (func_8008CD80(s0, *(int *)(s1 + 0xc), cfc2(26))) {
        func_8008CEFC(s1, s0, 3, 0x155);

        ctc2(p[0], 0);
        ctc2(p[1], 1);
        ctc2(p[2], 2);
        ctc2(p[3], 3);
        ctc2(p[4], 4);
        ctc2(p[5], 5);
        ctc2(p[6], 6);
        ctc2(p[7], 7);
    }
}
