/* z-ai/glm-5.3-flash, round 1 of 4: 21 word(s) differ */
#include "common.h"

typedef struct {
    u8 pad0[0x8A];
    u16 unk8A;
    u8 pad1[0x13C];
    u16 unk1C6;
} St_80112DC4;

extern St_80112DC4 *D_80112DC4;
extern int (*D_8010982C[])();

int func_800CDCD4(void)
{
    int r;

    r = D_8010982C[D_80112DC4->unk8A]();
    switch (r) {
    case 1:
        D_80112DC4->unk8A = D_80112DC4->unk8A + 1;
        return 0;
    case 0:
        return 0;
    case 2:
        D_80112DC4->unk1C6 = 0;
        return 0x4000000;
    default:
        return 0x4000000;
    }
}
