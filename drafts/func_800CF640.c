#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern Ovl2Dd0 *D_80112DD0;

#define OVL2_GS ((Ovl2Gs *)D_80112DC4)

void func_800CF640(int a)
{
    int i;

    i = a + (D_80112DD0->f2 << 2);
    if (i < D_80112DD0->f254) {
        func_800ED000(OVL2_GS->f1DC[D_80112DD0->f204[i]], 0x3C0, 0x100, 0x300, 1);
    }
}
