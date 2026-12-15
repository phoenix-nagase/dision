/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 64, built 68 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCE54;
extern void func_800339E0(void *);
extern void func_80033DC0(void);
extern char func_800331E0[];

void func_800342AC(void)
{
    int *p;

    p = D_800BCE54;
    *p = *p & -3;
    func_800339E0(func_800331E0);
    func_80033DC0();
}
