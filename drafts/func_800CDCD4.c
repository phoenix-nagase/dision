#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern int (*D_8010982C[])(void);

#define OVL2_GS ((Ovl2Gs *)D_80112DC4)

int func_800CDCD4(void)
{
    int r;
    int v;

    r = D_8010982C[OVL2_GS->f8A]();
    v = 0;
    switch (r) {
    case 0:
        v = 0;
        break;
    case 1:
        OVL2_GS->f8A++;
        v = 0;
        break;
    case 2:
        OVL2_GS->f1C6 = 0;
        v = 0x4000000;
        break;
    default:
        v = 0x4000000;
    }
    return v;
}
