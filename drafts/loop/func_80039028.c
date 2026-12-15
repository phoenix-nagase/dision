/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 188, built 192 (47 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCE5C;

void *func_80039028(void *a0)
{
    char *a1;
    int v;

    a1 = *(void **)(D_800BCE5C + ((*(u32 *)a0 >> 6) & 0xFC));

    *(u32 *)(a1 + 0) |= 0x14000;

    *(u16 *)(a1 + 0x18) = *(u16 *)((char *)a0 + 0x4);
    *(u16 *)(a1 + 0x1A) = *(u16 *)((char *)a0 + 0x6);
    *(u16 *)(a1 + 0x1C) = *(u16 *)((char *)a0 + 0x8);

    *(u32 *)(a1 + 0x8)  = *(u32 *)((char *)a0 + 0xC)  << 12;
    *(u32 *)(a1 + 0xC)  = *(u32 *)((char *)a0 + 0x10) << 12;
    *(u32 *)(a1 + 0x10) = *(u32 *)((char *)a0 + 0x14) << 12;

    if ((*(u32 *)a0 >> 14) & 1) {
        v = *(u8 *)(a1 + 5) | 0x8;
    } else {
        v = *(u8 *)(a1 + 5) & 0xF7;
    }
    *(u8 *)(a1 + 5) = v;

    return (char *)a0 + 0x18;
}
