/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 164, built 160 (26 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char *D_80112DF8;

void func_800EB388(void) {
    unsigned char *p;
    int v;

    func_800DEDF0(1, 0xE00);
    func_800DECA8(1, 9);
    p = D_80112DF8;
    p[1] = p[1] + 1;
    p = D_80112DF8;
    p[7] = 0;
    p = D_80112DF8;
    p[9] = 0;
    v = *D_80112DC0;
    *(unsigned char *)(v + 0x5C + 1) = 0x44;
    v = *D_80112DC0;
    *(unsigned char *)(v + 0x5C + 0x1E) = 0;
    p = D_80112DF8;
    D_800BCE60[0x95D] = p[6];
}
