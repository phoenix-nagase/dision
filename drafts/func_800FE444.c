#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char *D_80112E1C;

void func_800FE444(void)
{
    unsigned char *p, *q, *r;
    int i;

    p = (unsigned char *)D_800BCE60 + 0x95C;
    r = (unsigned char *)func_80027410(0x44);
    D_80112E1C = r;
    *D_80112E1C = 0;
    D_80112E1C[1] = 0;
    D_80112E1C[4] = 0;
    *(short *)(D_80112E1C + 2) = 0;
    D_80112E1C[5] = 0;
    *(short *)(D_80112E1C + 0x42) = 0;
    for (i = 0; i < 0x3C; i++) {
        q = p + i;
        if (q[0x2C0] != 0 || q[0x2FC] != 0 || q[0x338] != 0 || q[0x374] != 0) {
            D_80112E1C[6 + *(short *)(D_80112E1C + 0x42)] = i;
            *(short *)(D_80112E1C + 0x42) = *(unsigned short *)(D_80112E1C + 0x42) + 1;
        }
    }
    func_800DEDF0(0, 0x04000003);
    *(unsigned short *)((char *)D_80112DC4 + 0x86) = *(unsigned short *)((char *)D_80112DC4 + 0x86) + 1;
}
