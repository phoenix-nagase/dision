/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 36, built 40 (5 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern Unk800BCE60 *D_800BCE60;
extern char D_800B0DA0[];

void func_80038054(int idx, int off)
{
    *(unsigned char *)((char *)D_800BCE60 + 0x1038) = D_800B0DA0[off + idx * 4];
}
