/* z-ai/glm-5.3-flash, round 5 of 7: 9 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern Unk800DDA48 *D_800DDA48;
extern s32 func_800AF358(s32 arg);

int func_800D3EA8(int arg, u8 val)
{
    char *p;

    if (func_800AF358(*(s32 *)((char *)D_800DDA48 + 0x4)) == 1) {
        p = (char *)D_800DDA48 + arg;
        *(u8 *)(p + 0x34C) = val;
        return 0;
    }
    if (func_800AF358(*(s32 *)((char *)D_800DDA48 + 0x8)) == 1) {
        p = (char *)D_800DDA48 + arg;
        *(u8 *)(p + 0x34C) = val;
        return 1;
    }
    if (func_800AF358(*(s32 *)((char *)D_800DDA48 + 0xC)) == 1) {
        p = (char *)D_800DDA48 + arg;
        *(u8 *)(p + 0x34C) = val;
        return 2;
    }
    if (func_800AF358(*(s32 *)((char *)D_800DDA48 + 0x10)) == 1) {
        p = (char *)D_800DDA48 + arg;
        *(u8 *)(p + 0x34C) = val;
        return 3;
    }
    return -1;
}
