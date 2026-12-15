/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 156, built 164 (41 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800BCF50[];
extern void *D_800BD034;
extern int D_800BD024;
extern void *D_800BD02C;
extern void *D_800BD020;
extern int D_800BD028;
extern void *func_80027410(int);
extern void func_800566F0(void);

void func_80056198(void)
{
    char *p;
    int n;
    int i;

    n = *(int *)(D_800BCF50 + 0x14);
    p = *(char **)(D_800BCF50 + n) + 4;
    D_800BD034 = p;
    D_800BD024 = n;
    D_800BD02C = p + n * 4;
    p = func_80027410(0x18);
    D_800BD020 = p;
    *(int *)p = 0xFF;
    for (i = 0; i < 4; i++) {
        p[0x14 + i] = 0xFF;
        *(short *)(p + 0xC + 2 * i) = 0;
        *(short *)(p + 0x4 + 2 * i) = 0;
    }
    func_800566F0();
    D_800BD028 = 0;
}
