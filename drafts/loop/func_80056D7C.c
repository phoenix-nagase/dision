/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 96, built 104 (25 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BD048;
extern int *D_800BCD8C;
void func_80056C9C(void);
void func_8002C928(int, int, int, int, void (*)(void));

void func_80056D7C(void)
{
    char *p = D_800BD048;
    int a3 = (*(int *)((char *)D_800BCD8C + 4) != 0) << 14;

    if (p[5] != 0)
        a3 |= 0x800;

    func_8002C928(*(int *)(p + 0x11038), *(int *)(p + 0x11040),
                  *(int *)(p + 0x1103C), a3, func_80056C9C);
}
