/* z-ai/glm-5.3-flash, round 1 of 4: 11 word(s) differ */
#include "common.h"
#include "ace3/structs.h"

extern void *D_800BCE54;

void func_800337DC(void)
{
    void *p;
    int r;

    p = D_800BCE54;
    r = func_8002D3F4(*(int *)((char *)p + 0x10), *(int *)((char *)p + 0x14));
    *(int *)((char *)p + 0x14) = r;
}
