/* z-ai/glm-5.3-flash, round 7 of 7: 2 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

/* D_800DDA48 must be re-read on every use; the in-scope declaration is not
   volatile, so access it through a cast. */
void func_800D4F0C(void)
{
    Unk800DDA48 *p;
    int i;

    D_800DDA48 = (Unk800DDA48 *)func_80027410(0x360);
    p = (Unk800DDA48 *)func_80027410(0x80);
    *(s32 *)&(*(Unk800DDA48 *volatile *)&D_800DDA48)->pad2E8 = (s32)p;

    for (i = 0; i < 4; i++) {
        if (i < 3) {
            (*(Unk800DDA48 *volatile *)&D_800DDA48)->f2EC[i] =
                (char *)func_80027410(0x480);
        } else {
            (*(Unk800DDA48 *volatile *)&D_800DDA48)->f2F8 =
                (char *)func_80027410(0x480);
        }
    }

    for (i = 0; i < 7; i++) {
        p = (Unk800DDA48 *)func_80027410(0x180);
        if (i < 6) {
            (*(Unk800DDA48 *volatile *)&D_800DDA48)->f2FC[i] =
                (Unk800DDA48_2FC *)p;
        } else {
            (*(Unk800DDA48 *volatile *)&D_800DDA48)->f314 =
                (Unk800DDA48_2FC *)p;
        }
    }
}
