/* z-ai/glm-5.3-flash, round 1 of 4: 5 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern void *D_800DD9DC;

void func_800DA714(int id, short a1, short a2, short a3, short a4)
{
    int t;
    int base;

    if ((unsigned)id < 0x20) {
        base = (int)D_800DD9DC;
        t = id * 12;
        *(volatile short *)(*(volatile int *)(base + 0x20) + t + 0xA) = a1;
        *(volatile short *)(*(volatile int *)(base + 0x20) + t + 0x4) = a2;
        *(volatile short *)(*(volatile int *)(base + 0x20) + t + 0x6) = a3;
        *(volatile short *)(*(volatile int *)(base + 0x20) + t + 0x8) = a4;
    }
}
