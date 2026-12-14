/* z-ai/glm-5.3-flash, round 5 of 7: 6 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800BCE48 *D_800BCE48;
extern Unk800DD9D0 *D_800DD9D0;
void func_8002DB4C(int);
void func_800DBB30(void);

void func_800CFA94(void)
{
    char *a;

    if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x10)
    {
        a = (char *)D_800BCE48;
        *(short *)&D_800DD9D0->f48 = 5;
        *(short *)((char *)D_800DD9D0 + 0x4E) = 0;
        *(unsigned short *)((char *)D_800DD9D0 + 0xDC) = *(unsigned short *)(a + 0x8);
        *(unsigned short *)((char *)D_800DD9D0 + 0xDE) = *(unsigned short *)(a + 0xC);
        func_8002DB4C(0x59);
    }
    else if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20)
    {
        *(short *)&D_800DD9D0->f48 = 4;
        *(short *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_8002DB4C(0x3B);
    }

    func_800DBB30();
}
