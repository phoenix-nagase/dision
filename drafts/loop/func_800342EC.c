/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 116, built 120 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

Unk800BCE60 *D_800BCE60;
int *D_800BCE54;

extern void func_80035044(void);
extern void func_800339E0(void (*f)(void));
extern void func_8003329C(void);
extern int func_80035184(int, int);
extern void func_80033DC0(void);

void func_800342EC(void)
{
    *(int *)D_800BCE60 = *(int *)D_800BCE60 | 0x2000000;
    *D_800BCE54 = *D_800BCE54 & -3;
    func_80035044();
    func_800339E0(func_8003329C);
    D_800BCE54[5] = func_80035184(*(int *)((char *)D_800BCE60 + 0xC), D_800BCE54[5]);
    func_80033DC0();
}
