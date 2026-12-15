/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 152, built 156 (31 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char *D_800BCF90;
extern char *func_8007FDB4(char *, int, int);

void func_80093484(char *a0, int a1)
{
    char *v1;

    v1 = func_8007FDB4(D_800BCF90 + 0x33C0, 1, 6);
    if (v1 == 0)
        return;

    *(int *)(v1 + 4) = *(int *)(a0 + 0xC);
    *(int *)(v1 + 8) = *(int *)(a0 + 0x10);

    if (a1 != 0) {
        *(short *)(v1 + 0x14) = 1;
        *(int *)(v1 + 0x10) = *(int *)(a0 + 4);
    } else {
        *(short *)(v1 + 0x14) = 0;
    }

    *(int *)v1 = 0x10000000 | *(short *)(a0 + 2);
    *(short *)(v1 + 0x16) = *(short *)(a0 + 0xA);
}
