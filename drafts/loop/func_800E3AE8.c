/* z-ai/glm-5.3-flash, round 1 of 4: 13 word(s) differ */
#include "common.h"

extern char *D_80112DF0;

void func_800E3AE8(void) {
    char *p;
    int i;

    p = *(char **)(D_80112DF0 + 0x2E8);
    *(int *)(p + 4) = 0x990426;
    p = *(char **)(D_80112DF0 + 0x2E8);
    *(char *)(p + 8) = 0;
    i = 0;
    p = *(char **)(D_80112DF0 + 0x2E8);
    *(char *)(p + 9) = 0;
    while (i < 0x70) {
        p = *(char **)(D_80112DF0 + 0x2E8);
        *(char *)(p + i + 0x10) = 0;
        i = i + 1;
    }
    p = *(char **)(D_80112DF0 + 0x2E8);
    *(int *)(p + 0xC) = 0;
}
