/* z-ai/glm-5.3-flash, round 4 of 7: 21 word(s) differ */
#include "common.h"

extern char *D_80112DF8;
extern void func_800E6A6C(int, int);
extern int func_800E47B0(int);

int func_800E9EC4(void) {
    int r;

    func_800E6A6C(*(u8 *)(D_80112DF8 + 0xA), *(short *)(D_80112DF8 + 0x1A));
    r = func_800E47B0(*(u8 *)(D_80112DF8 + 4));
    if (r == 0) {
        return 1;
    }
    if (r == -1) {
        *(u8 *)(D_80112DF8 + 1) += 4;
    }
    if (r == 1) {
        *(u8 *)(D_80112DF8 + 1) += 1;
    }
    return 1;
}
