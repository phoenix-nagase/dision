/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 64, built 80 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800C6570[];
extern unsigned char D_800BCE98;
extern unsigned char D_800BCE99;

void func_8002F254(void)
{
    char *p;
    int i;

    D_800BCE98 = 0;
    D_800BCE99 = 0;
    p = D_800C6570;
    for (i = 0; i < 0x20; i++) {
        p[0] = 0xFF;
        p[1] = 0xFF;
        *(short *)&p[2] = -1;
        p += 4;
    }
}
