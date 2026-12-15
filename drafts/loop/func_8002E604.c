/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 72, built 80 (20 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_8002E604(void)
{
    int i;
    char *p;

    for (i = 0, p = (char *)D_800C5830; i < 0x18; i++, p += 0x14) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0xFF;
        p[0x10] = 0x80;
        p[0x11] = 0x80;
        *(short *)&p[0x12] = 0;
    }
}
