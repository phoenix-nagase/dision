/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 64, built 68 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCE54;
extern void func_800339E0(void *);
extern void func_80033DC0(void);
extern char func_8003307C[];

void func_80034000(void)
{
    *(int *)D_800BCE54 &= -4;
    func_800339E0(func_8003307C);
    func_80033DC0();
}
