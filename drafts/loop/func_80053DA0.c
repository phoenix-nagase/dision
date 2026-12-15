/* z-ai/glm-5.3-flash, round 3 of 6: 21 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800BCEB4;
extern int D_800BCE54;
extern int D_800BCEB0;

void func_80053DA0(void)
{
    int *a;
    int *b;
    int *c;

    a = (int *)D_800BCEB4;
    b = (int *)D_800BCE54;
    c = (int *)D_800BCEB0;
    a[4] = 0;
    a[7] = *(unsigned char *)(*(int *)(b + 2) + (int)c + 0x34);
    if (*(unsigned char *)(*(int *)(b + 2) + (int)c + 0x34) == 1)
    {
        a[5] = *(int *)(*(int *)(b + 2) * 4 + (int)c + 0x38);
    }
}
