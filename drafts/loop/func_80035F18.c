/* z-ai/glm-5.3-flash, round 6 of 7: 30 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BCE60;
extern short D_800B0B84[];
extern char *D_800BCE50;
extern char *D_800BCBE0;
extern int func_8002C63C();
extern int func_80027410();
extern void func_8002C82C();
extern void func_800357B4();
extern void func_800357C0();

int func_80035F18(void)
{
    char *p;
    short v;

    v = *(short *)(D_800BCE60 + 0x38E);
    p = D_800BCE50;
    *(int *)(p + 0x60) = func_8002C63C(p + 0x60);
    *(int *)(D_800BCBE0 + 8) = 1;
    func_8002C82C(p + 0x60, 1, func_80027410(), func_800357B4, D_800BCBE0);
    func_800357C0();
    return 0x4000000;
}
