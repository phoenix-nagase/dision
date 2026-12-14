/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 92, built 100 (10 word(s) differ word by word) */
#include "common.h"

extern void func_800DA9A8(int, int);
extern void func_800D4140(void);
extern int func_800D4158(void);
extern int *D_800BCE60[];
extern short *D_800DD9D0[];

void func_800D12A4(void)
{
    *(unsigned short *)((char *)D_800DD9D0[0] + 0x4E) =
        *(unsigned short *)((char *)D_800DD9D0[0] + 0x4E) + 1;
    func_800DA9A8(1, 0x27);
    func_800DA9A8(4, 0x18);
    func_800D4140();
    *(int *)((char *)D_800BCE60[0] + 0x968) = func_800D4158();
}
