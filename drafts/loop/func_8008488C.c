/* claude-sonnet-5-5, round 1 of 2: size differs: retail 236, built 232 (59 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_80084318(int, int, int, int);

int func_8008488C(int a0, int a1, int a2)
{
    unsigned int *p = (unsigned int *)a1;
    unsigned int *q;
    int m;

    if (a2 == 0)
        return a1;
    m = 1;
    if (a2 < 0) {
        m = 2;
        a2 = -a2;
    }
    p[0] = (((unsigned int)(a1 + 0x10)) & 0xFFFFFF) | 0x3000000;
    p[1] = (m << 5) | 0xE1000218;
    p[2] = 0xE20C4318;
    p[3] = 0;
    q = (unsigned int *)func_80084318(a1 + 0x10, 0x46D6, 0xFF88FF60, 0xF00140);
    q[1] = 0xE1000220;
    q[0] = 0x3000000;
    q[2] = 0xE2000000;
    q[3] = 0;
    *(unsigned int *)a0 = (*(unsigned int *)a0 & 0xFF000000) | (a1 & 0xFFFFFF);
    return (int)(q + 4);
}
