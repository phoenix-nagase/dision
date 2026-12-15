/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 196, built 188 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 D_800C6610[];
extern u8 D_800C6630[];
extern void func_8002E834(void *arg0);

void func_8002F620(void)
{
    int i;
    int ff;
    u8 *p;
    u8 *q;
    u8 *r;

    *(u32 *)D_800C6610 = 0;
    ff = 0xFF;
    q = D_800C6630;
    r = D_800C6630 + 0x24;
    for (i = 0; i < 4; i++) {
        p = D_800C6610 + i;
        func_8002DDA8(p[4]);
        func_8002DDA8(p[8]);
        func_8002DDA8(p[12]);
        p[4] = ff;
        p[8] = ff;
        p[12] = ff;
        *(u32 *)q = 0;
        *(u32 *)(q + 8) = -1;
        func_8002E834(r);
        q += 0x5C;
        r += 0x5C;
    }
}
