/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 120, built 156 (26 word(s) differ word by word) */
#include "common.h"

extern int *D_80112DF0;

int func_800E25D4(void)
{
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x34C) = 1;
    *(volatile int *)(*(volatile int *)&D_80112DF0 + 0x28) = 1;
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x348) = 0;
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x34A) = 0;
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x350) = 0;
    *(volatile short *)(*(volatile int *)&D_80112DF0 + 0x30) = 0;
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x34D) = 1;
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x349) = 0;
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x34B) = 0;
    *(volatile unsigned char *)(*(volatile int *)&D_80112DF0 + 0x351) = 0;
    *(volatile short *)(*(volatile int *)&D_80112DF0 + 0x32) = 0;
    *(volatile int *)(*(volatile int *)&D_80112DF0 + 0x354) = 0;
    return 1;
}
