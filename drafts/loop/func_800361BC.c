/* z-ai/glm-5.3-flash, round 4 of 7: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern short D_800B0BD0[];

unsigned char *D_800BCE60;
int *D_800BCE50;
int *D_800BCBE0;

extern int func_8002C63C(int *, int);
extern int func_80027410(int);
extern void func_8002C82C(int *, int, int, void (*)(void));
extern void func_800357C0(void);
void func_800357B4(void);

int func_800361BC(void) {
    int t;

    D_800BCE50[0x18] = D_800B0BD0[D_800BCE60[0x3A6]];
    t = func_80027410(func_8002C63C(D_800BCE50 + 0x18, 1));
    D_800BCBE0[2] = 1;
    func_8002C82C(D_800BCE50 + 0x18, 1, t, func_800357B4);
    func_800357C0();
    return 0x4000000;
}
