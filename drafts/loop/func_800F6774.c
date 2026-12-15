/* z-ai/glm-5.3-flash, round 5 of 7: 46 word(s) differ */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

int *func_800F6774(int *p, int mode) {
    short arr[4];
    int *base = p;
    int *end = base + 3;
    int *q;

    if (mode == 0) {
        arr[2] = 0x140;
        arr[0] = 0;
        arr[1] = 0;
        arr[3] = 0x1E0;
    } else if (mode == 1) {
        arr[0] = 0x14;
        arr[1] = 0x46;
        arr[2] = 0x80;
        arr[3] = 0xF0;
    }

    func_800A8F20(base, arr);

    q = (int *)D_80112DC4[2];
    *base = (*base & 0xFF000000) | (*q & 0xFFFFFF);
    q = (int *)D_80112DC4[2];
    *q = (*q & 0xFF000000) | ((int)base & 0xFFFFFF);

    return end;
}
