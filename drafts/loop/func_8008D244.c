/* claude-sonnet-5-5, round 1 of 2: size differs: retail 260, built 132 (65 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_8008CD80();
extern void func_8008CEFC();

void func_8008D244(int *a0)
{
    int *p = a0 + 4;
    int v = *(int *)((char *)D_800BCE60 + 0x28);

    ((short *)p)[0x11] = -1;
    ((short *)p)[0x12] = 2;
    ((short *)p)[0x10] = 0;
    p[10] = 0x24;
    p[11] = (v << 9) + v;
    if (func_8008CD80(p, a0[3], 0)) {
        func_8008CEFC(a0, p, 5, 0x13E);
    }
}
