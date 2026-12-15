/* z-ai/glm-5.3-flash, round 3 of 6: 10 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern u32 D_800C6FD0[];
extern u8 *D_800BCEC0;
extern int func_80047B00(int);
extern void func_80047D68(int);

int func_80047A54(void)
{
    u32 *p;
    u8 *q;
    int i;
    int off;

    i = 2;
    p = D_800C6FD0 + 2;
    off = 0x170;
top:
    q = D_800BCEC0 + off;
    {
        u32 v = *p;
        if (~v & 0x10000) {
            *p = v & 0xFFFEFFFF;
            if (q[0x60] == 0xFF)
                return 0;
            if (func_80047B00(i) == 1)
                func_80047D68(i);
        }
    }
    p++;
    i++;
    off += 0xB8;
    if (i < 0x20)
        goto top;
}
