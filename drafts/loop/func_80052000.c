/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 96, built 104 (25 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void **D_800BCE4C[];
extern char *D_800BCEFC;

int func_80052000(int a0)
{
    void *p1;
    char *p2;
    int a1;

    p1 = D_800BCE4C[a0];
    p2 = (char *)D_800BCEFC + a0 * 40;
    a1 = *(int *)(p2 + 0x18);
    if (a1 == 0)
        return 0;
    a1 = *(unsigned char *)a1;
    if (a1 == 0)
        return 0;
    return func_8008130C((int)p1 + 8, (a1 & 0x7F) - 1);
}
