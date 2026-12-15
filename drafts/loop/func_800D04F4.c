/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 148, built 152 (35 word(s) differ word by word) */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char D_80112DD0[];

void func_800D04F4(void) {
    func_800DECA8(0, 3);
    *(char *)(D_80112DD0) = 0;
    func_800DEDF0(0, 0xB);
    func_800DEE08(5, 0, 0, 0);
    func_800DEE08(3, 0, 0, 0);
    func_800DEE08(4, 0, 0, 0);
    func_800DEF94(1, *(unsigned char *)(*D_80112DC4 + 0x7E) + 1);
}
