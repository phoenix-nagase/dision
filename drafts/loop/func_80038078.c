/* z-ai/glm-5.3-flash, round 2 of 5: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"

extern char D_800B0E94[];
Unk800BCE60 *D_800BCE60;

int func_80038078(int a0, int a1)
{
    unsigned char *p = (unsigned char *)&D_800B0E94[a1 * 2 + a0];
    int v = *p;
    *(unsigned char *)((char *)D_800BCE60 + 0x3A8) = v;
    return v;
}
