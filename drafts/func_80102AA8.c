#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_80112DAC;

void func_80102AA8(void)
{
    char *a0;
    char *s2;
    char *v1;
    unsigned short a2, v0;
    int a1, s0;
    short x, y;

    a0 = *(char **)(D_80112DAC + 0x9C8);
    s2 = *(char **)((int)D_80112DAC + (*(unsigned char *)(a0 + 3) << 2) + 0x9DC);
    *(short *)(s2 + 2) = *(unsigned char *)(a0 + 2);
    *(unsigned short *)(s2 + 4) = *(unsigned short *)(*(char **)(D_80112DAC + 0x9C8) + 4);
    a2 = *(unsigned short *)(s2 + 0xC);
    *(unsigned short *)(s2 + 6) = *(unsigned short *)(*(char **)(D_80112DAC + 0x9C8) + 4);
    v1 = *(char **)(D_80112DAC + 0x9C8);
    s0 = *(short *)(v1 + 6) - 0x80;
    a1 = *(short *)(v1 + 0xA) - 0x80;
    x = (s0 << 7) - a2;
    v0 = *(unsigned short *)(s2 + 0x10);
    y = (a1 << 7) - v0;
    *(short *)(s2 + 0x16) = func_800A7BB8((short)(s0 << 7) - (short)a2, (short)(a1 << 7) - (short)v0);
    *(short *)(s2 + 8) = func_800A62F8(x * x + y * y) / *(short *)(*(char **)(D_80112DAC + 0x9C8) + 4);
}
