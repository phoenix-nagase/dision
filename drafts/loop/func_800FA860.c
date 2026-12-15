/* z-ai/glm-5.3-flash, round 2 of 5: 8 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern int func_800DEF94(int, int);
extern int func_800DEE84(int);
extern void func_800F9CF0(void);
extern short *D_80112E10;
extern char D_800BCE60[];

void func_800FA860(void)
{
    func_800DEF94(1, 1);
    func_800DEF94(4, 0);
    if (func_800DEE84(8) == 2)
    {
        D_80112E10[0] = 4;
        D_80112E10[1] = 0;
    }
    if (*(int *)(D_800BCE60 + 0x96C) & 0x10)
    {
        func_800F9CF0();
    }
}
