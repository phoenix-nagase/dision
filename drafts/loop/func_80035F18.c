/* claude-opus-5-5, round 2 of 2: 8 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern short D_800B0B84[];
char *D_800BCE50;
char *D_800BCBE0;
extern int func_8002C63C();
extern void func_8002C82C();
extern void func_800357B4();
extern void func_800357C0();

int func_80035F18(void)
{
    void *t;

    *(int *)(D_800BCE50 + 0x60) = D_800B0B84[*(short *)((char *)D_800BCE60 + 0x38E)];
    t = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    *(int *)(D_800BCBE0 + 8) = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, t, func_800357B4);
    func_800357C0();
    return 0x4000000;
}
