/* z-ai/glm-5.3-flash, round 5 of 7: 2 word(s) differ */
#include "common.h"

extern int func_80027410(int);
extern int D_80112DAC[];

void func_80105F78(void) {
    int i;

    *(short *)(D_80112DAC[0] + 0x9CC) = 0;
    for (i = 0; i < 8; i++) {
        *(int *)(D_80112DAC[0] + i * 4 + 0xA5C) = func_80027410(4);
    }
}
