/* z-ai/glm-5.3-flash, round 1 of 4: 15 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern unsigned long D_800BCE54;
extern unsigned long D_800BCE5C;

void func_800794D8(int arg0)
{
    Unk800BCE54_28 *temp;
    int flag;

    temp = *(Unk800BCE54_28 **)(D_800BCE54 + 0x28);
    flag = temp->f50;
    if (!(flag & 0x800))
    {
        func_800793C4(temp, arg0 == 0 ? 1 : 2, *(Unk800BCE4C **)&D_800BCE5C);
        func_80035740(1);
    }
}
