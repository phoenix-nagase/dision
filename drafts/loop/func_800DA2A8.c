/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 152, built 136 (33 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern int *D_800DDA60;
extern void func_800A0E88(int *, int);
extern int func_800A1308(int);

int func_800DA2A8(int arg)
{
    int *p;
    int v1;
    int a0;

    func_800A0E88(D_800DDA60 + 6, 5);
    if (func_800A1308(1)) {
        p = D_800DDA60;
        v1 = (int)(p + 6);
        a0 = (int)(p + 0xA6);
    } else {
        p = D_800DDA60;
        v1 = (int)(p + 0x38);
        a0 = (int)(p + 0x138);
    }
    if (arg == 0) {
        return v1;
    }
    if (arg == 1) {
        return a0;
    }
    return 1;
}
