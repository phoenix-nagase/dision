/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 152, built 160 (40 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *D_800BCBA8;

int func_8002B46C(void)
{
    int *p;
    int v;

    p = D_800BCBA8;
    if (*(u8 *)((char *)p + 0x28) & 0x10)
        return 0;
    v = p[3];
    if ((unsigned)(v - 1) >= 2)
        return 0;
    if (p[0] != 2)
        return 0;
    if (p[1] != p[0])
        return 0;
    if (!CdControl(7, 0, (char *)p + 0x28))
        return 0;
    p = D_800BCBA8;
    p[0] = 0;
    p[1] = 0;
    return 1;
}
