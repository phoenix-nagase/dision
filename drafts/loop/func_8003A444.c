/* z-ai/glm-5.3-flash, round 2 of 5: 15 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern unsigned char D_800C6D60[];
extern unsigned char D_800C6D6E;
extern unsigned char D_800C6D73;
int func_8003A4E8(void);

int func_8003A444(void)
{
    int a0;

    a0 = D_800C6D60[0x13];
    if (a0 == 0xFF && D_800C6D60[0xE] == 0xFF &&
        (*(u32 *)((char *)D_800BCE60 + 0x12C) & 0x2000))
    {
        a0 = func_8003A4E8();
    }
    if (!(*(u32 *)((char *)D_800BCE60 + 0x128) & 0x2000))
    {
        a0 = D_800C6D6E;
    }
    D_800C6D73 = a0;
    return a0 == 0xFF ? -1 : a0;
}
