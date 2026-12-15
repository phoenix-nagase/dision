/* z-ai/glm-5.3-flash, round 1 of 4: 11 word(s) differ */
#include "common.h"

extern int *D_80112DC4;
extern char *D_80112DD0;
extern void func_800ED000();

void func_800CF504(int a0, int a1)
{
    func_800ED000(
        *(int *)((char *)*(int *)((char *)D_80112DC4 + 0x1D4) +
                 (unsigned char)D_80112DD0[a1 + a0 * 4 + 0x204] * 4),
        0x3C0, 0x154, 0x180, 6);
}
