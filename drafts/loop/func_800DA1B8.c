/* claude-sonnet-5-5, round 1 of 4: 15 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800BCE60 *D_800BCE60;

void func_800DA1B8(void) {
    char *a3 = (char *)D_800BCE60 + 0x95C;
    char *v0;
    char *a0;
    char *a1;
    int i;
    int j;
    int a2;

    v0 = (char *)D_800BCE60 + 0xA0F;
    i = 0xB3;
    do {
        v0[0x43C] = 0;
        i--;
        v0--;
    } while (i >= 0);

    i = 0x4F;
    v0 = a3 + i;
    do {
        v0[0x3EC] = 0;
        i--;
        v0--;
    } while (i >= 0);

    j = 0;
    a2 = 0xD2F0;
    a1 = a3;
    a0 = a3;
    do {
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
        *(int *)(a1 + 0x4F0) = 0;
        *(int *)(a1 + 0x5E0) = 0;
        a1 += 4;
        j++;
        a0 += 2;
    } while (j < 0x3C);

    *(int *)(a3 + 0x6D0) = 0;
    *(int *)(a3 + 0x6D4) = 0;
    *(int *)(a3 + 0x6D8) = 0;
}
