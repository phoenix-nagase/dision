/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 108 (27 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCE54;

void *func_80038E98(void *a0)
{
    /* struct at 0x28 of *D_800BCE54 */
    short *dst = *(short **)((char *)D_800BCE54 + 0x28);
    short *src = (short *)((char *)a0 + 4);

    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    *(int *)((char *)dst + 4)  = *(int *)((char *)a0 + 0xC) << 12;
    *(int *)((char *)dst + 8)  = *(int *)((char *)a0 + 0x10) << 12;
    *(int *)((char *)dst + 0xC) = *(int *)((char *)a0 + 0x14) << 12;
    return (char *)a0 + 0x18;
}
