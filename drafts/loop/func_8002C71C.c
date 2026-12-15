/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 144, built 152 (37 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern unsigned char *D_800BCBBC;

void func_8002C71C(int arg)
{
    unsigned char *p;
    unsigned char *q;
    int i;
    int n;

    p = D_800BCBBC;
    *(p + 0x14C) = 5;
    q = D_800BCBBC;
    *(int *)(q + 0x148) = 1;
    *(q + 0x14D) = 0;
    p = D_800BCBBC;
    *(int *)(q + 0x15C) = 0;
    i = *(int *)p;
    n = *(int *)(p + 4);
    if (n < i)
        return;
    i &= 0xF;
    for (;;) {
        q = p + 8 + i * 20;
        if ((unsigned)(*q - 3) < 2)
            *q = 0;
        p = D_800BCBBC;
        n = *(int *)(p + 4);
        i = i + 1;
        if (n < i)
            break;
        i &= 0xF;
    }
}
