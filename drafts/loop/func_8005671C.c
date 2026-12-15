/* z-ai/glm-5.3-flash, round 1 of 4: 16 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BD030;
extern int D_800BD028;

void func_8005671C(int arg)
{
    char *p = D_800BD030;

    p[7] = 0xFF;
    p[6] = 0xFF;
    *(int *)p = arg;
    *(short *)(p + 4) = 0;
    p[9] = 0;
    p[8] = 0;
    D_800BD028 = 2;
    *(int *)(p + 0xC) = 0;
    func_8002CC44(0, 0, 0);
}
