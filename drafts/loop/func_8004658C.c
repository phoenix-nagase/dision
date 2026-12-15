/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 116, built 124 (23 word(s) differ word by word) */
#include "common.h"

extern void *D_800BCE54;
extern void *D_800BCE60;

void func_8004658C(void) {
    int pad[2];
    char *a0;

    func_8004BED4();
    func_80045240();
    a0 = *(char **)&D_800BCE54;
    if (*(int *)(a0 + 4) & 4) {
        if (*(short *)(*(int *)&D_800BCE60 + 0x38C) != 9 || *(int *)(a0 + 8) <= 0) {
            func_80048658();
        }
    }
}
