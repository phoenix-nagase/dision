/* z-ai/glm-5.3-flash, round 2 of 5: 2 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern Unk800DDA48 *D_800DDA48;
extern int func_800ADE38();

int func_800D5DB4(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (((*(u8 *)(*(int *)((char *)D_800DDA48 + 0x2E8) + 8) >> i) & 1) == 0) {
            continue;
        } else {
            int off = i * 4;

            if (func_800ADE38((char *)(*(int *)((char *)D_800DDA48 + 0x2EC + off)) + 8,
                              (char *)D_800BCE60 + 0x948)) {
                continue;
            }
            if (*(int *)(*(int *)((char *)D_800DDA48 + 0x2EC + off) + 4) ==
                *(int *)((char *)D_800BCE60 + 0x968)) {
                return i;
            }
        }
    }
    return -1;
}
