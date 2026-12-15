/* z-ai/glm-5.3-flash, round 1 of 4: 17 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

u8 * volatile D_800BCE60;
extern char D_800B0BD0[];

void func_80036130(void) {
    unsigned int b;
    u8 *p;
    u8 *t;

    p = (u8 *)D_800BCE60;
    p[0x3A6] = p[0x3A6] + 1;

    p = (u8 *)D_800BCE60;
    b = p[0x3A6];
    p[0x3A6] = b % 37;

    p = (u8 *)D_800BCE60;
    b = p[0x3A6];
    t = (u8 *)D_800B0BD0 + b * 4;
    *(s16 *)&p[0x38C] = t[2];
    *(s16 *)&p[0x38E] = t[3];
}
