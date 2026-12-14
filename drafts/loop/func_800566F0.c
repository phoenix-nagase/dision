/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 44, built 48 (8 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern int func_80027410(int);
extern void func_8005671C(int);
extern int D_800BD030;

void func_800566F0(void)
{
    D_800BD030 = func_80027410(0x10);
    func_8005671C(0);
}
