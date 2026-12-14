/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 224, built 232 (34 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;
extern int func_800D5970();
extern void func_800ADEA8();
extern void func_800CE3F4();
extern void func_8002DB4C();

void func_800CEB90(void)
{
    char *p = (char *)D_800BCE60;

    if (*(s32 *)(p + 0x128) & 0x10)
    {
        if (*(s32 *)(p + 0x12C) & 0x10)
        {
            char *q;
            int r;

            *(s16 *)((char *)D_800DD9D0 + 0x4C) = 2;
            *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
            r = func_800D5970(0);
            q = (char *)D_800BCE60;
            func_800ADEA8(q + 0x948, r);
            func_800CE3F4();
            q = (char *)D_800BCE60;
            *(s32 *)(q + 0x964) = *(s32 *)(q + 0x964) & ~1;
            func_8002DB4C(0x59, q);
        }
    }

    p = (char *)D_800BCE60;
    if (*(s32 *)(p + 0x128) & 0x20)
    {
        if (*(s32 *)(p + 0x12C) & 0x20)
        {
            *(s16 *)((char *)D_800DD9D0 + 0x4C) = 0;
            *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
            func_8002DB4C(0x3B, 0);
        }
    }
}
