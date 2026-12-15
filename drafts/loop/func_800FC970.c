/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 256, built 260 (63 word(s) differ word by word) */
#include "common.h"

extern unsigned char *D_80112E18;
extern int func_800FCC7C(void);
extern void func_800AC9F0(int, int);
extern void func_800ACA6C(int, int);
extern void func_800FCA70(unsigned char *, int);

int func_800FC970(int arg)
{
    if (D_80112E18[4] != 0)
        return 1;

    if (func_800FCC7C() == 0)
    {
        if (*(int *)(D_80112E18 + 0x11068) <= 0)
            D_80112E18[4] = 1;
        else
            *(int *)(D_80112E18 + 0x11068) = *(int *)(D_80112E18 + 0x11068) - 1;
    }
    else
    {
        D_80112E18[3] = 0;
        func_800AC9F0(*(int *)(D_80112E18 + 8 + 4 * D_80112E18[0]), D_80112E18[5] | 2);
        func_800ACA6C(*(int *)(D_80112E18 + 0x10 + 4 * D_80112E18[1]), *(short *)(D_80112E18 + 0x11068 + 0x1056));
        func_800FCA70(D_80112E18, arg);
        *(int *)(D_80112E18 + 0x11068) = 0x12C;
    }
    return 0;
}
