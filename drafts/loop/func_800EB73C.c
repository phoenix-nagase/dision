/* claude-sonnet-5-5, round 3 of 6: size differs: retail 520, built 516 (43 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern unsigned char *D_80112DF8;
extern unsigned char D_80112750[];

void func_800EB73C(void)
{
    int r;
    int t;

    *(unsigned char *)(D_800BCE60 + 0x95E) = 0;
    if (func_800E264C() == 0)
        return;
    r = func_8002B504();
    if (r == 0) {
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = 0x49;
        return;
    }
    t = D_80112750[*(short *)(D_800BCE60 + 0x38C)];
    if (t == 3 || r == 3)
        goto set1;
    if (r == 4 || r == -1) {
        if (t == 1)
            *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = D_80112DF8[0x18] + 0x46;
        t = D_80112750[*(short *)(D_800BCE60 + 0x38C)];
        if (t == 2)
            *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = D_80112DF8[0x18] + 0x47;
        func_8002B428();
        *(short *)(D_80112DF8 + 0x18) = 0x1F;
        D_80112DF8[1]++;
        return;
    }
    if (r == 1) {
        if (t == r) {
            D_80112DF8[2] = r;
            return;
        }
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = D_80112DF8[0x18] + 0x47;
        func_8002B428();
        *(short *)(D_80112DF8 + 0x18) = 0x1F;
        D_80112DF8[1]++;
    }
    if (r == 2) {
        if (D_80112750[*(short *)(D_800BCE60 + 0x38C)] == r) {
set1:
            D_80112DF8[2] = 1;
            return;
        }
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = D_80112DF8[0x18] + 0x46;
        func_8002B428();
        *(short *)(D_80112DF8 + 0x18) = 0x1F;
        D_80112DF8[1]++;
    }
}
