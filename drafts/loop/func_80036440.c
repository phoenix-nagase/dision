/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 132, built 136 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCE48;
extern int *D_800BCE60;

void func_80036440(int arg)
{
    int *p = D_800BCE48;

    *p |= 4;

    if (D_800BCE60[1]) {
        func_800363B0(arg, 0, 0, 0x100, 0, 0, 0x140, p);
    } else {
        func_800363B0(arg, 0, 0, 0, 0, 0x100, 0x140, p);
    }
}
