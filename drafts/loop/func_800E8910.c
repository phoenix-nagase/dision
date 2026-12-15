/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 232, built 228 (44 word(s) differ word by word) */
#include "common.h"

typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[2];
    u8 b4;
    u8 pad5[4];
    u8 b9;
} St_80112DF8;

extern St_80112DF8 *D_80112DF8;
extern St_80112DF8 **D_80112DC0;

extern int func_800DEE84(int);
extern int func_800E4760(u8);
extern int func_800DEE08(int, int, int, int);
extern int func_800DEDF0(int, int);

void func_800E8910(void)
{
    int r;

    if (func_800DEE84(3) != 2)
        return;

    r = func_800E4760(D_80112DF8->b4);
    if (r == 0)
        return;

    if (r == 1) {
        func_800DEE08(3, 3, -1, -1);
        D_80112DF8->b1 = D_80112DF8->b1 + 1;
        D_80112DF8->b9 = r;
    } else if (r == -1) {
        func_800DEE08(3, 3, -1, -1);
        D_80112DF8->b1 = D_80112DF8->b1 + 2;
        func_800DEDF0(1, 0xC01);
        D_80112DC0[23]->b1 = 0x50;
    }
}
