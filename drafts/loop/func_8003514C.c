/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 56, built 60 (15 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern int *D_800BCE54;
Unk800BCE60 *D_800BCE60;

void func_8003514C(void)
{
    Unk800BCE60 *c;
    int *p;
    int v;

    c = D_800BCE60;
    p = D_800BCE54;
    v = *p;
    *p = v | 0x40;
    if (*(int *)((char *)c + 0x12C) & 0x40) {
        *p = v | 0x60;
    }
}
