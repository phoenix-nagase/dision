/* z-ai/glm-5.3-flash, round 2 of 5: 42 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern Unk800BCE60 *D_800BCE60;
extern char *D_800BCE54;
extern char *D_800BD098;

void func_80033104(void)
{
    int buf[6];
    char *p;
    char *s;

    if ((~*(u32 *)D_800BCE60) & 0x20000000) {
        p = D_800BCE54;
        if ((~*(u32 *)(p + 4)) & 0x1000) {
            s = p + 0x28;
            func_800729DC();
            func_80045898();
            func_80038A3C();
            func_800517F4();
            func_8004658C();
            func_8006C5B4();
            func_8007DAC8();
            func_800850D8();
            buf[0] = *(u32 *)(D_800BD098 + 0x1C);
            func_8003A23C(buf);
            *(u32 *)(s + 0xBC) = buf[4];
            *(u32 *)(D_800BD098 + 0x18) = buf[5];
        }
    }
}
