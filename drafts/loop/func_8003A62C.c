/* z-ai/glm-5.3-flash, round 5 of 7: 13 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern unsigned char D_800C6D72[];
extern int D_800C6FD0[];

int func_8003A62C(void)
{
    int b;
    int x;
    int t;

    b = D_800C6D72[0];
    x = ((short *)D_800BCE60)[0x1C6];
    if (x != 0x16)
        return -1;

    if (b == 0xFF)
        goto L;

    t = D_800C6FD0[b];
    if (!(t & 0x100))
        goto L;
    if (t & 0x400)
        return 0xB;
L:
    return -1;
}
