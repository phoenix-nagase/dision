/* z-ai/glm-5.3-flash, round 2 of 5: 16 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern Unk800BCE60 *D_800BCE60;

void func_800DA1B8(void) {
    Unk800BCE60 *p = D_800BCE60;
    char *a3 = (char *)p + 0x95C;
    char *v0;
    char *a0;
    int *a1;
    int a2;
    int i;
    int j;

    v0 = (char *)p + 0xA0F;
    for (i = 0xB3; i >= 0; i--) {
        v0[0x43C] = 0;
        v0--;
    }

    i = 0x4F;
    v0 = a3 + i;
    for (; i >= 0; i--) {
        v0[0x3EC] = 0;
        v0--;
    }

    a2 = 0xD2F0;
    a1 = (int *)a3;
    a0 = a3;
    for (j = 0; j < 0x3C; j++) {
        v0 = a3 + j;
        v0[0x374] = 0;
        v0[0x338] = 0;
        v0[0x2FC] = 0;
        v0[0x2C0] = 0;
        v0[0x3B0] = 0;
        *(short *)(a0 + 0x1D0) = a2;
        *(short *)(a0 + 0x158) = a2;
        *(short *)(a0 + 0xE0) = a2;
        *(short *)(a0 + 0x68) = a2;
        *(short *)(a0 + 0x248) = a2;
        a1[0x13C] = 0;
        a1[0x178] = 0;
        a1++;
        a0 += 2;
    }

    *(int *)(a3 + 0x6D0) = 0;
    *(int *)(a3 + 0x6D4) = 0;
    *(int *)(a3 + 0x6D8) = 0;
}
