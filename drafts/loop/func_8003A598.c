/* z-ai/glm-5.3-flash, round 4 of 7: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"

extern char D_800C6D60[];

int func_8003A598(void)
{
    volatile unsigned char *p = (volatile unsigned char *)D_800C6D60;
    int v = p[0x12];

    if (v != 0xFF)
        return v;
    return -1;
}
