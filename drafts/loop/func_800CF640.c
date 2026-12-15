/* z-ai/glm-5.3-flash, round 2 of 5: 11 word(s) differ */
#include "common.h"

extern char *D_80112DD0;
extern char *D_80112DC4;

void func_800ED000(int, int, int, int, int);

void func_800CF640(int param)
{
    char *s = D_80112DD0;
    int a0;
    int v1;

    a0 = param + (*(unsigned char *)(s + 2) << 2);
    v1 = *(int *)(s + 0x254);
    if (a0 < v1) {
        char *p = s + a0;
        int base = *(int *)(D_80112DC4 + 0x1DC);

        func_800ED000(*(int *)(base + (*(unsigned char *)(p + 0x204) << 2)),
                      0x3C0, 0x100, 0x300, 1);
    }
}
