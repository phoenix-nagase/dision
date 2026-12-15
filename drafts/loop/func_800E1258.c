/* z-ai/glm-5.3-flash, round 5 of 7: 5 word(s) differ */
#include "common.h"

struct S_80112DC0 {
    char pad[0x5C];
    unsigned char *unk5C;
    char pad2[0x170 - 0x60];
    short f170;
    short f172;
};

extern struct S_80112DC0 *D_80112DC0;

extern void func_8010097C(void);

int func_800E1258(void) {
    short t = D_80112DC0->f172;

    if (t == 0 || t == 2) return 0;

    if (t == 1) {
        if ((short)D_80112DC0->f170 < 0x78)
            D_80112DC0->f170 = D_80112DC0->f170 + 1;
        else {
            D_80112DC0->f172 = 2;
            func_8010097C();
        }
    }

    if (D_80112DC0->f172 == 3) {
        if ((short)D_80112DC0->f170 > 0)
            D_80112DC0->f170 = D_80112DC0->f170 - 1;
        else
            D_80112DC0->f172 = 0;
    }

    {
        struct S_80112DC0 *p = D_80112DC0;
        if ((short)p->f170 < 0x1F)
            p->unk5C[2] = 0;
        else
            p->unk5C[2] = 1;
    }
}
