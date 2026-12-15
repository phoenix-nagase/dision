/* z-ai/glm-5.3-flash, round 2 of 5: 16 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_8002474C[];
extern void *D_800BCE54[];
extern void *D_800BCE5C[];

void func_80079564(s32 arg0)
{
    int local[3];

    local[0] = *(s32 *)(D_8002474C + 0);
    local[1] = *(s32 *)(D_8002474C + 4);
    local[2] = *(s32 *)(D_8002474C + 8);
    func_800793C4((Unk800BCE54_28 *)D_800BCE54[10], local[arg0],
                  (Unk800BCE4C *)*(void **)D_800BCE5C);
    func_80035740(0);
}
